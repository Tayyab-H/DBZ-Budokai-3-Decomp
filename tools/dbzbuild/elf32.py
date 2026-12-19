#!/usr/bin/env python3
"""Inspect 32-bit ELF metadata and compare function layouts from Ghidra CSVs.

Uses only the Python standard library. It never executes or extracts the input.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import re
import struct
from collections import defaultdict
from pathlib import Path


ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
PROGRAM_HEADER = struct.Struct("<IIIIIIII")
SECTION_HEADER = struct.Struct("<IIIIIIIIII")
SYMBOL = struct.Struct("<IIIBBH")
REL = struct.Struct("<II")
RELA = struct.Struct("<IIi")

SHT_NAMES = {
    0: "NULL", 1: "PROGBITS", 2: "SYMTAB", 3: "STRTAB", 4: "RELA",
    5: "HASH", 6: "DYNAMIC", 7: "NOTE", 8: "NOBITS", 9: "REL",
    10: "SHLIB", 11: "DYNSYM", 14: "INIT_ARRAY", 15: "FINI_ARRAY",
    16: "PREINIT_ARRAY", 17: "GROUP", 18: "SYMTAB_SHNDX",
}
PF_NAMES = ((1, "X"), (2, "W"), (4, "R"))
SHF_NAMES = ((1, "W"), (2, "A"), (4, "X"), (0x10, "M"), (0x20, "S"))
PATH_HINT = re.compile(
    rb"(?i)(?:(?<![a-z0-9_?$])[a-z0-9_./\\-]+\.(?:c|cc|cpp|cxx|h|hpp|o|a|lib|mwcats)(?=$|[\s:;,)'\"!])|"
    rb"\bassert(?:ion)?\b|\b(?:mwcc|mwld|compile|compiling)\b|[a-z]:[\\/])"
)


def checked_slice(data: bytes, offset: int, size: int, what: str) -> bytes:
    if offset < 0 or size < 0 or offset + size > len(data):
        raise ValueError(f"{what} lies outside the file (offset={offset:#x}, size={size:#x})")
    return data[offset : offset + size]


def c_string(data: bytes, offset: int) -> str:
    if offset < 0 or offset >= len(data):
        return ""
    end = data.find(b"\0", offset)
    if end < 0:
        end = len(data)
    return data[offset:end].decode("utf-8", "replace")


def flag_text(flags: int, names: tuple[tuple[int, str], ...]) -> str:
    result = "".join(label for bit, label in names if flags & bit)
    return result or "-"


class Elf32:
    def __init__(self, path: Path):
        self._load(path.read_bytes(), path)

    @classmethod
    def from_bytes(cls, data: bytes, name: str = "<memory>") -> Elf32:
        """Inspect immutable bytes with the same validation as a file-backed ELF."""
        instance = cls.__new__(cls)
        instance._load(bytes(data), Path(name))
        return instance

    def _load(self, data: bytes, path: Path) -> None:
        self.path, self.data = path, data
        if len(self.data) < ELF_HEADER.size:
            raise ValueError("file is shorter than an ELF32 header")
        fields = ELF_HEADER.unpack_from(self.data)
        ident = fields[0]
        if ident[:4] != b"\x7fELF":
            raise ValueError("missing ELF magic")
        if ident[4] != 1 or ident[5] != 1:
            raise ValueError("expected ELF32, little-endian input")
        (
            _ident, self.etype, self.machine, self.version, self.entry,
            self.phoff, self.shoff, self.flags, self.ehsize, self.phentsize,
            self.phnum, self.shentsize, self.shnum, self.shstrndx,
        ) = fields
        if self.ehsize < ELF_HEADER.size:
            raise ValueError("invalid ELF header size")
        self.programs = self._programs()
        self.sections = self._sections()
        self._name_sections()

    def _programs(self) -> list[dict[str, int]]:
        if not self.phnum:
            return []
        if self.phentsize < PROGRAM_HEADER.size:
            raise ValueError("program header entry is too small")
        programs = []
        for index in range(self.phnum):
            offset = self.phoff + index * self.phentsize
            values = PROGRAM_HEADER.unpack(checked_slice(self.data, offset, PROGRAM_HEADER.size, "program header"))
            p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = values
            programs.append(dict(type=p_type, offset=p_offset, vaddr=p_vaddr, paddr=p_paddr,
                                 filesz=p_filesz, memsz=p_memsz, flags=p_flags, align=p_align))
        return programs

    def _sections(self) -> list[dict[str, int | str]]:
        if not self.shnum:
            return []
        if self.shentsize < SECTION_HEADER.size:
            raise ValueError("section header entry is too small")
        sections: list[dict[str, int | str]] = []
        for index in range(self.shnum):
            offset = self.shoff + index * self.shentsize
            values = SECTION_HEADER.unpack(checked_slice(self.data, offset, SECTION_HEADER.size, "section header"))
            name, stype, flags, addr, file_offset, size, link, info, align, entsize = values
            sections.append(dict(index=index, name_offset=name, type=stype, flags=flags,
                                 addr=addr, offset=file_offset, size=size, link=link,
                                 info=info, align=align, entsize=entsize))
        return sections

    def _name_sections(self) -> None:
        if self.shstrndx >= len(self.sections):
            raise ValueError("section-name string table index is out of range")
        table = self.sections[self.shstrndx]
        names = checked_slice(self.data, int(table["offset"]), int(table["size"]), "section-name table")
        for section in self.sections:
            section["name"] = c_string(names, int(section["name_offset"]))

    def vaddr_to_offset(self, address: int, size: int) -> int | None:
        for segment in self.programs:
            if segment["type"] != 1:
                continue
            delta = address - segment["vaddr"]
            if delta >= 0 and delta + size <= segment["filesz"]:
                return segment["offset"] + delta
        return None

    def summary(self) -> list[str]:
        lines = [
            f"ELF: {self.path}",
            f"SHA-256: {hashlib.sha256(self.data).hexdigest()}",
            f"Size: {len(self.data):,} bytes; type={self.etype}; machine={self.machine}; "
            f"entry=0x{self.entry:08X}; flags=0x{self.flags:08X}",
            f"Program headers: {self.phnum}; section headers: {self.shnum}; "
            f"section-name table index: {self.shstrndx}",
            "Segments:",
        ]
        for index, segment in enumerate(self.programs):
            lines.append(
                f"  [{index:2}] type={segment['type']:2} flags={flag_text(segment['flags'], PF_NAMES)} "
                f"file=0x{segment['offset']:08X}+0x{segment['filesz']:X} "
                f"vaddr=0x{segment['vaddr']:08X} mem=0x{segment['memsz']:X}"
            )
        lines.append("Sections:")
        for section in self.sections:
            stype = int(section["type"])
            name = str(section["name"])
            link = int(section["link"])
            link_name = str(self.sections[link]["name"]) if link < len(self.sections) and link else "-"
            lines.append(
                f"  [{int(section['index']):2}] {name or '<unnamed>':24} "
                f"{SHT_NAMES.get(stype, f'0x{stype:X}'):10} {flag_text(int(section['flags']), SHF_NAMES):3} "
                f"addr=0x{int(section['addr']):08X} off=0x{int(section['offset']):08X} "
                f"size=0x{int(section['size']):X} entsz=0x{int(section['entsize']):X} link={link_name}"
            )
        self._append_symbol_summary(lines)
        self._append_relocation_summary(lines)
        self._append_metadata_strings(lines)
        return lines

    def _append_symbol_summary(self, lines: list[str]) -> None:
        lines.append("Symbol tables:")
        found = False
        for section in self.sections:
            if section["type"] not in (2, 11):
                continue
            found = True
            size, ent_size = int(section["size"]), int(section["entsize"])
            count = size // ent_size if ent_size else 0
            lines.append(f"  {section['name']}: {count} entries")
            if not ent_size or ent_size < SYMBOL.size:
                continue
            link = int(section["link"])
            if link >= len(self.sections):
                lines.append("    invalid associated string-table index")
                continue
            strtab_section = self.sections[link]
            strtab = checked_slice(self.data, int(strtab_section["offset"]), int(strtab_section["size"]), "symbol string table")
            raw = checked_slice(self.data, int(section["offset"]), size, "symbol table")
            named = []
            for offset in range(0, len(raw) - ent_size + 1, ent_size):
                nameoff, value, sym_size, info, other, shndx = SYMBOL.unpack_from(raw, offset)
                name = c_string(strtab, nameoff)
                if name:
                    named.append((value, sym_size, info, shndx, name))
            if not named:
                lines.append("    no named symbols")
            for value, sym_size, info, shndx, name in named[:100]:
                lines.append(f"    0x{value:08X} size={sym_size:6} bind/type=0x{info:02X} shndx={shndx} {name}")
            if len(named) > 100:
                lines.append(f"    ... {len(named) - 100} more named symbols")
        if not found:
            lines.append("  no .symtab/.dynsym sections")

    def _append_relocation_summary(self, lines: list[str]) -> None:
        lines.append("Relocations:")
        found = False
        for section in self.sections:
            if section["type"] not in (4, 9):
                continue
            found = True
            entsize = int(section["entsize"]) or (RELA.size if section["type"] == 4 else REL.size)
            count = int(section["size"]) // entsize if entsize else 0
            target = int(section["info"])
            target_name = str(self.sections[target]["name"]) if target < len(self.sections) else "?"
            lines.append(f"  {section['name']}: {count} entries; target={target_name}")
        if not found:
            lines.append("  no SHT_REL/SHT_RELA sections")

    def _append_metadata_strings(self, lines: list[str]) -> None:
        named = [section for section in self.sections if re.search(r"(?i)(mwcats|debug|line|comment)", str(section["name"]))]
        lines.append("Relevant metadata sections:")
        if not named:
            lines.append("  none named .mwcats, .debug*, .line, or .comment")
        for section in named:
            lines.append(f"  {section['name']}: {int(section['size'])} bytes")
            if section["type"] == 8:
                continue
            payload = checked_slice(self.data, int(section["offset"]), int(section["size"]), str(section["name"]))
            strings = re.findall(rb"[\x20-\x7e]{4,}", payload)
            for value in strings[:80]:
                lines.append(f"    {value.decode('ascii', 'replace')}")
            if len(strings) > 80:
                lines.append(f"    ... {len(strings) - 80} more strings")
        hints: list[tuple[int, str]] = []
        for match in re.finditer(rb"[\x20-\x7e]{4,}", self.data):
            value = match.group(0)
            if PATH_HINT.search(value):
                hints.append((match.start(), value.decode("ascii", "replace")))
        lines.append("Source/object/library/assert/compiler-string candidates (whole-file printable strings):")
        if not hints:
            lines.append("  none matched the candidate patterns")
        for offset, value in hints[:200]:
            lines.append(f"  file+0x{offset:08X}: {value}")
        if len(hints) > 200:
            lines.append(f"  ... {len(hints) - 200} more candidate strings")


def read_inventory(path: Path) -> list[dict[str, str]]:
    with path.open("r", newline="", encoding="utf-8-sig") as source:
        rows = list(csv.DictReader(source))
    if not rows or not {"address", "name", "body_bytes"}.issubset(rows[0]):
        raise ValueError(f"{path} needs address,name,body_bytes columns")
    return rows


def function_hashes(elf: Elf32, inventory: list[dict[str, str]]) -> list[dict[str, object]]:
    result = []
    for row in inventory:
        try:
            address = int(row["address"], 16)
            size = int(row["body_bytes"], 0)
        except (TypeError, ValueError):
            continue
        if size <= 0:
            continue
        offset = elf.vaddr_to_offset(address, size)
        if offset is None:
            continue
        body = checked_slice(elf.data, offset, size, f"function {row['name']}")
        result.append({"address": address, "size": size, "name": row["name"],
                       "digest": hashlib.sha256(body).hexdigest()})
    return sorted(result, key=lambda item: int(item["address"]))


def compare_function_order(left: Elf32, right: Elf32, left_csv: Path, right_csv: Path) -> list[str]:
    a = function_hashes(left, read_inventory(left_csv))
    b = function_hashes(right, read_inventory(right_csv))
    a_by_hash: dict[str, list[dict[str, object]]] = defaultdict(list)
    b_by_hash: dict[str, list[dict[str, object]]] = defaultdict(list)
    for item in a:
        a_by_hash[str(item["digest"])].append(item)
    for item in b:
        b_by_hash[str(item["digest"])].append(item)
    common = set(a_by_hash) & set(b_by_hash)
    pairs = []
    for digest in common:
        # Duplicate byte-identical functions are paired by address order; they
        # remain explicitly ambiguous in the report rather than being guessed.
        left_items = a_by_hash[digest]
        right_items = b_by_hash[digest]
        for left_item, right_item in zip(left_items, right_items):
            pairs.append((left_item, right_item, len(left_items) > 1 or len(right_items) > 1))
    pairs.sort(key=lambda pair: int(pair[0]["address"]))
    right_order = sorted(pairs, key=lambda pair: int(pair[1]["address"]))
    right_rank = {id(pair): index for index, pair in enumerate(right_order)}
    inversions = 0
    ranks = [right_rank[id(pair)] for pair in pairs]
    for index, rank in enumerate(ranks):
        inversions += sum(1 for later in ranks[index + 1 :] if rank > later)
    lines = [
        f"Function inventory A: {len(a)} functions map to file-backed load segments",
        f"Function inventory B: {len(b)} functions map to file-backed load segments",
        f"Exact-byte common function fingerprints: {len(pairs)}",
        f"Exact-fingerprint order inversions among paired functions: {inversions}",
        "First common function address pairs (exact body bytes only):",
    ]
    for left_item, right_item, ambiguous in pairs[:80]:
        note = " [duplicate fingerprint; pairing ambiguous]" if ambiguous else ""
        lines.append(
            f"  A 0x{int(left_item['address']):08X} -> B 0x{int(right_item['address']):08X} "
            f"size={int(left_item['size']):5} {left_item['name']} / {right_item['name']}{note}"
        )
    if not pairs:
        lines.append("  no exact body fingerprints matched")
    lines.append("Note: changed functions require Ghidra-based relocation-aware alignment; this is a strict exact-byte lower bound.")
    return lines


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("elf", type=Path, help="ELF to inspect (for example the extracted EE executable)")
    parser.add_argument("--compare", type=Path, help="second ELF for a metadata-level comparison")
    parser.add_argument("--functions-a", type=Path, help="Ghidra CSV inventory for the first ELF")
    parser.add_argument("--functions-b", type=Path, help="Ghidra CSV inventory for --compare")
    args = parser.parse_args()
    try:
        first = Elf32(args.elf)
        print("\n".join(first.summary()))
        if args.compare:
            second = Elf32(args.compare)
            print("\nComparison ELF:")
            print("\n".join(second.summary()))
            if bool(args.functions_a) != bool(args.functions_b):
                raise ValueError("provide both --functions-a and --functions-b, or neither")
            if args.functions_a and args.functions_b:
                print("\nFunction order comparison:")
                print("\n".join(compare_function_order(first, second, args.functions_a, args.functions_b)))
        elif args.functions_a or args.functions_b:
            raise ValueError("--functions-a/--functions-b require --compare")
    except (OSError, ValueError, struct.error) as error:
        parser.error(str(error))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
