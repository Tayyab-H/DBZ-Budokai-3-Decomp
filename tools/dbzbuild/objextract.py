#!/usr/bin/env python3
"""Extract one MIPS function and its relocations into a minimal ELF object.

Section-symbol references are retained as explicit undefined base symbols so
MWLD can resolve them from a target link map. Named function/object references
from sibling definitions are externalized for the one-function link. No
relocation is silently resolved or discarded.
"""

from __future__ import annotations

import argparse
import json
import struct
from pathlib import Path

from .elf32 import Elf32, checked_slice, c_string
import hashlib
SYMBOL = struct.Struct("<IIIBBH")
REL = struct.Struct("<II")
RELA = struct.Struct("<IIi")


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()

ELF_HEADER = struct.Struct("<16sHHIIIIIHHHHHH")
SECTION_HEADER = struct.Struct("<IIIIIIIIII")


def symbol_table(elf: Elf32, section_index: int) -> tuple[list[dict], bytes]:
    section = elf.sections[section_index]
    if section["type"] not in (2, 11):
        raise ValueError("the selected relocation section does not link to a symbol table")
    strings_section = elf.sections[int(section["link"])]
    strings = checked_slice(elf.data, int(strings_section["offset"]),
                            int(strings_section["size"]), "symbol strings")
    raw = checked_slice(elf.data, int(section["offset"]), int(section["size"]),
                        str(section["name"]))
    entsize = int(section["entsize"])
    if entsize < SYMBOL.size or len(raw) % entsize:
        raise ValueError("unsupported symbol table layout")
    symbols = []
    for offset in range(0, len(raw), entsize):
        name_offset, value, size, info, other, shndx = SYMBOL.unpack_from(raw, offset)
        symbols.append({"name": c_string(strings, name_offset), "value": value,
                        "size": size, "info": info, "other": other,
                        "shndx": shndx})
    return symbols, strings


def pair_hi_lo(relocations: list, body: bytes) -> list:
    """Order REL entries so every R_MIPS_HI16 is immediately followed by its R_MIPS_LO16.

    REL HI16 carries no addend; the linker computes it from the *next* LO16 entry.
    Source objects (and the extraction filter) can leave a HI16 with no LO16 after
    it, and MWLD then takes the carry from unrelated relocations elsewhere in the
    link, so the result depends on the rest of the image. Pair each HI16 with the
    nearest following LO16 of the same symbol whose base register is the lui's
    destination; everything else keeps offset order.
    """
    HI16, LO16 = 5, 6
    ordered = sorted(relocations, key=lambda r: r[0])

    def word(off):
        return struct.unpack_from("<I", body, off)[0]

    def writes(w: int, reg: int) -> bool:
        op = w >> 26
        if op == 0:
            return ((w >> 11) & 31) == reg and (w & 63) not in (8, 24, 25, 26, 27)  # jr, mult/div have no rd write
        if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1E,
                  0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37):
            return ((w >> 16) & 31) == reg
        return False

    lo_index = {loc: i for i, (loc, typ, _) in enumerate(ordered) if typ == LO16}
    partner_of: dict[int, int] = {}  # HI16 index -> LO16 index
    taken: set[int] = set()
    for i, (loc, typ, key) in enumerate(ordered):
        if typ != HI16:
            continue
        rt = (word(loc) >> 16) & 31
        for off in range(loc + 4, min(len(body), loc + 4 + 4 * 96), 4):
            j = lo_index.get(off)
            if j is not None and j not in taken and ordered[j][2] == key and ((word(off) >> 21) & 31) == rt:
                partner_of[i] = j
                taken.add(j)
                break
            if writes(word(off), rt):
                break
    # GNU convention: each HI16 immediately precedes its LO16; everything else in offset order.
    his_before: dict[int, list[int]] = {}
    for hi, lo in partner_of.items():
        his_before.setdefault(lo, []).append(hi)
    out = []
    for i, entry in enumerate(ordered):
        if i in partner_of:
            continue  # emitted right before its LO16
        for hi in sorted(his_before.get(i, [])):
            out.append(ordered[hi])
        out.append(entry)
    return out


def repair_trailing_hi16(
    relocations: list, body: bytes, fixed_addresses: dict[str, int],
) -> tuple[list, list[dict]]:
    """Bound MWLD's forward LO16 search for address-bound extracted objects.

    For a HI16 after the last LO16, only move the existing relocation record
    ahead of a genuine same-symbol LO16. Its signed addend must produce the
    same high half for every possible same-symbol LO16 at the fixed address.
    No code, symbol, relocation offset, or relocation record is synthesized.
    """
    hi16, lo16 = 5, 6
    entries = list(relocations)
    last_lo = max((i for i, (_, kind, _) in enumerate(entries) if kind == lo16), default=-1)
    trailing = [entry for entry in entries[last_lo + 1:] if entry[1] == hi16]
    repairs = []

    def word(offset: int) -> int:
        if offset < 0 or offset % 4 or offset + 4 > len(body):
            raise ValueError(f"invalid HI16/LO16 instruction offset {offset:#x}")
        return struct.unpack_from("<I", body, offset)[0]

    for hi in trailing:
        offset, _, key = hi
        symbol = key[1]
        address = fixed_addresses.get(symbol)
        lows = [(i, loc) for i, (loc, kind, other) in enumerate(entries)
                if kind == lo16 and other == key]
        insn = word(offset)
        if address is None or not 0 <= address <= 0xFFFFFFFF or not lows or insn >> 26 != 15:
            raise ValueError(f"unpaired MWLD HI16 at {offset:#x} for {symbol}: no proven fixed pair")

        def high_after(low_offset: int) -> int:
            low = word(low_offset) & 0xFFFF
            signed_low = low - (0x10000 if low & 0x8000 else 0)
            return ((address + ((insn & 0xFFFF) << 16) + signed_low + 0x8000) >> 16) & 0xFFFF

        high = {high_after(loc) for _, loc in lows}
        if len(high) != 1:
            raise ValueError(f"unpaired MWLD HI16 at {offset:#x} for {symbol}: ambiguous carry")

        # Prefer the last unused LO16; otherwise precede the whole same-symbol
        # HI16 run so any existing immediate pair remains together.
        choices = []
        for index, loc in reversed(lows):
            insert = index
            while insert and entries[insert - 1][1] == hi16:
                insert -= 1
            if all(other == key for _, _, other in entries[insert:index]):
                choices.append((insert != index, insert, loc))
        if not choices:
            raise ValueError(f"unpaired MWLD HI16 at {offset:#x} for {symbol}: no safe order")
        _, insert, low_offset = min(choices, key=lambda row: row[0])
        at = entries.index(hi)
        if at <= insert:
            raise ValueError(f"unpaired MWLD HI16 at {offset:#x} for {symbol}: unexpected order")
        entries.insert(insert, entries.pop(at))
        repairs.append({"symbol": symbol, "hi_offset": offset, "lo_offset": low_offset,
                        "fixed_address": address, "high_half": high.pop()})
    return entries, repairs


def extract(input_path: Path, function_name: str,
            section_targets: dict[tuple[str, int], str] | None = None,
            relocation_symbol_overrides: dict[int, str] | None = None,
            output_symbol_name: str | None = None, *, fixed_addresses: dict[str, int] | None = None) -> tuple[bytes, dict]:
    section_targets = section_targets or {}
    relocation_symbol_overrides = relocation_symbol_overrides or {}
    output_symbol_name = output_symbol_name or function_name
    if not output_symbol_name or "\0" in output_symbol_name:
        raise ValueError("output function symbol must be a nonempty ELF name")
    source = Elf32(input_path)
    if source.machine != 8 or source.etype != 1:
        raise ValueError("input must be a relocatable ELF32 MIPS object")
    symtab_index = next((int(s["index"]) for s in source.sections
                         if s["type"] == 2 and int(s["entsize"]) >= SYMBOL.size), None)
    if symtab_index is None:
        raise ValueError("input has no ELF32 symbol table")
    symbols, _ = symbol_table(source, symtab_index)
    matches = [(i, s) for i, s in enumerate(symbols)
               if s["name"] == function_name and (int(s["info"]) & 0xF) == 2
               and int(s["size"]) > 0]
    if len(matches) != 1:
        raise ValueError(f"expected one function symbol named {function_name!r}")
    target_symbol_index, target_symbol = matches[0]
    text_index = int(target_symbol["shndx"])
    if text_index >= len(source.sections) or source.sections[text_index]["name"] != ".text":
        raise ValueError("selected function is not in .text")
    text = source.sections[text_index]
    start, size = int(target_symbol["value"]), int(target_symbol["size"])
    if start + size > int(text["size"]) or size % 4:
        raise ValueError("function extent is outside .text or not instruction aligned")
    source_body = checked_slice(source.data, int(text["offset"]) + start,
                                size, function_name)
    body = bytearray(source_body)

    external: dict[tuple[int, str], dict] = {}
    relocations: list[tuple[int, int, tuple[int, str]]] = []
    relocation_evidence = []
    for section in source.sections:
        if int(section["type"]) not in (4, 9) or int(section["info"]) != text_index:
            continue
        if int(section["type"]) == 4:
            raw = checked_slice(source.data, int(section["offset"]),
                                int(section["size"]), str(section["name"]))
            entsize = int(section["entsize"]) or RELA.size
            if entsize < RELA.size or len(raw) % entsize:
                raise ValueError("unsupported RELA section layout")
            items = [(RELA.unpack_from(raw, off)[0], RELA.unpack_from(raw, off)[1],
                      RELA.unpack_from(raw, off)[2], True)
                     for off in range(0, len(raw), entsize)]
        else:
            raw = checked_slice(source.data, int(section["offset"]),
                                int(section["size"]), str(section["name"]))
            entsize = int(section["entsize"]) or REL.size
            if entsize < REL.size or len(raw) % entsize:
                raise ValueError("unsupported REL section layout")
            items = [(REL.unpack_from(raw, off)[0], REL.unpack_from(raw, off)[1],
                      None, False) for off in range(0, len(raw), entsize)]
        old_symbols, _ = symbol_table(source, int(section["link"]))
        for loc, info, addend, is_rela in items:
            if not start <= loc < start + size:
                continue
            local = loc - start
            if local + 4 > size:
                raise ValueError("relocation extends beyond selected function")
            old_index, reloc_type = info >> 8, info & 0xFF
            if old_index >= len(old_symbols):
                raise ValueError("relocation has an invalid symbol index")
            old = old_symbols[old_index]
            shndx = int(old["shndx"])
            old_name = str(old["name"])
            word = struct.unpack_from("<I", body, local)[0]
            relocation_override = relocation_symbol_overrides.get(local)
            if shndx == 0:
                if not old_name:
                    raise ValueError(f"undefined relocation at {local:#x} has no symbol name")
                # An explicit per-relocation binding (original address) wins over the name.
                new_name = relocation_override or old_name
                key = (0, new_name)
            elif (int(old["info"]) & 0xF) == 3 and shndx < len(source.sections):
                source_section = source.sections[shndx]
                section_name = str(source_section["name"]) or f"section_{shndx}"
                if relocation_override:
                    new_name = relocation_override
                    resolution_mode = "section_relocation_rebound_to_explicit_target_symbol"
                else:
                    section_addend = ((word & 0x03FFFFFF) << 2) if reloc_type == 4 else None
                    section_target_key = ((section_name, section_addend)
                                          if section_addend is not None else None)
                    mapped_name = (section_targets.get(section_target_key)
                                   if section_target_key is not None and reloc_type == 4
                                   else None)
                    if mapped_name:
                        new_name = mapped_name
                        # Convert a section-relative call to a named target symbol.
                        word &= 0xFC000000
                        struct.pack_into("<I", body, local, word)
                        resolution_mode = "section_relative_addend_rebound_to_target_symbol"
                    else:
                        new_name = "__reference_base_" + "_".join(
                            part for part in section_name.strip(".").split(".") if part)
                        resolution_mode = "section_base_symbol_retained"
                key = (0, new_name)
            elif (shndx < len(source.sections) and old_name
                  and (int(old["info"]) & 0xF) in (1, 2)):
                # A whole-translation-unit object may define helpers or globals
                # referenced by the selected function. Externalize the named
                # symbol so the target link map supplies its address while the
                # original relocation/addend remain intact. Generated data
                # (strings, tables) may be rebound to its original address.
                if relocation_override:
                    new_name = relocation_override
                    resolution_mode = "named_data_symbol_rebound_to_original_address"
                else:
                    new_name = old_name
                    resolution_mode = "defined_named_symbol_externalized_for_function_extraction"
                key = (0, new_name)
            else:
                raise ValueError(
                    f"relocation at {local:#x} references a defined non-section symbol "
                    f"{old_name!r}; preserve or explicitly map that symbol before extraction"
                )
            external.setdefault(key, {"name": new_name, "source_symbol": old_name,
                                      "source_section": (source.sections[shndx]["name"]
                                                         if shndx < len(source.sections) else None),
                                      "source_value": int(old["value"]),
                                      "relocation_type": reloc_type,
                                      "resolution_mode": (resolution_mode
                                                          if shndx != 0 else "undefined_symbol")})
            if is_rela:
                # RELA's explicit addend is added to the instruction field by
                # the linker. The output uses REL, so keep the instruction and
                # reject nonzero explicit addends rather than changing meaning.
                if addend not in (None, 0):
                    raise ValueError("nonzero RELA addend cannot be represented by this extractor")
            relocations.append((local, reloc_type, key))
            relocation_evidence.append({"offset": f"0x{local:X}", "type": reloc_type,
                                        "source_symbol": old_name or f"section:{section_name}",
                                        "link_symbol": new_name,
                                        "implicit_addend_word": f"0x{word:08X}",
                                        "explicit_addend": addend,
                                        "resolution_mode": (resolution_mode
                                                            if shndx != 0 else "undefined_symbol")})

    # Rebuild a minimal ET_REL file with only .text, .rel.text and the symbols
    # required by the selected function's relocations.
    string_table = bytearray(b"\0")
    name_offsets: dict[str, int] = {}
    for name in [output_symbol_name, *(row["name"] for row in external.values())]:
        if name not in name_offsets:
            name_offsets[name] = len(string_table)
            string_table.extend(name.encode("utf-8") + b"\0")
    sym_entries = [SYMBOL.pack(0, 0, 0, 0, 0, 0)]
    sym_entries.append(SYMBOL.pack(name_offsets[output_symbol_name], 0, size,
                                   0x12, 0, 1))
    external_indices = {}
    for index, (key, row) in enumerate(external.items(), start=2):
        external_indices[key] = index
        sym_entries.append(SYMBOL.pack(name_offsets[row["name"]], 0, 0,
                                       0x12 if row["relocation_type"] == 4 else 0x00,
                                       0, 0))
    relocations = pair_hi_lo(relocations, bytes(body))
    relocation_repairs = []
    if fixed_addresses is not None:
        relocations, relocation_repairs = repair_trailing_hi16(relocations, bytes(body), fixed_addresses)
    rel_data = b"".join(REL.pack(loc, (external_indices[key] << 8) | reloc_type)
                        for loc, reloc_type, key in relocations)

    shstr = b"\0.text\0.rel.text\0.symtab\0.strtab\0.shstrtab\0"
    sh_name = {name: shstr.index(name.encode("ascii") + b"\0")
               for name in (".text", ".rel.text", ".symtab", ".strtab", ".shstrtab")}
    payloads = [bytes(body), rel_data, b"".join(sym_entries), bytes(string_table), shstr]
    offsets = []
    cursor = ELF_HEADER.size
    for index, payload in enumerate(payloads):
        alignment = 8 if index == 0 else 4
        cursor = (cursor + alignment - 1) & ~(alignment - 1)
        offsets.append(cursor)
        cursor += len(payload)
    shoff = (cursor + 3) & ~3
    sections = [SECTION_HEADER.pack(0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    sections.append(SECTION_HEADER.pack(sh_name[".text"], 1, 0x6, 0,
                                        offsets[0], len(payloads[0]), 0, 0,
                                        max(4, int(text["align"])), 0))
    sections.append(SECTION_HEADER.pack(sh_name[".rel.text"], 9, 0, 0,
                                        offsets[1], len(payloads[1]), 3, 1, 4, REL.size))
    sections.append(SECTION_HEADER.pack(sh_name[".symtab"], 2, 0, 0,
                                        offsets[2], len(payloads[2]), 4, 1, 4, SYMBOL.size))
    sections.append(SECTION_HEADER.pack(sh_name[".strtab"], 3, 0, 0,
                                        offsets[3], len(payloads[3]), 0, 0, 1, 0))
    sections.append(SECTION_HEADER.pack(sh_name[".shstrtab"], 3, 0, 0,
                                        offsets[4], len(payloads[4]), 0, 0, 1, 0))
    ident = bytearray(b"\x7fELF\x01\x01\x01\0" + bytes(8))
    header = ELF_HEADER.pack(bytes(ident), 1, 8, 1, 0, 0, shoff,
                             source.flags, ELF_HEADER.size, 32, 0,
                             SECTION_HEADER.size, len(sections), 5)
    output = bytearray(shoff + len(sections) * SECTION_HEADER.size)
    output[:len(header)] = header
    for offset, payload in zip(offsets, payloads):
        output[offset:offset + len(payload)] = payload
    for i, section in enumerate(sections):
        at = shoff + i * SECTION_HEADER.size
        output[at:at + SECTION_HEADER.size] = section
    evidence = {
        "format": "reference-function-object-extraction-v1",
        "source_object": str(input_path), "source_object_sha256": sha256(source.data),
        "function": function_name, "link_symbol": output_symbol_name,
        "source_section": ".text",
        "source_value": f"0x{start:X}", "function_size": size,
        "source_body_sha256": sha256(source_body),
        "normalized_object_text_sha256": sha256(bytes(body)),
        "relocations": relocation_evidence,
        "external_symbols": list(external.values()),
        "output_object_sha256": sha256(bytes(output)),
        "claim_scope": "extracted original object body with relocations retained; section-base symbols must be resolved by the consuming link map",
    }
    if relocation_repairs:
        evidence["mwld_hi16_order_repairs"] = relocation_repairs
    return bytes(output), evidence


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("object", type=Path)
    parser.add_argument("symbol")
    parser.add_argument("output", type=Path)
    parser.add_argument("--evidence", type=Path)
    parser.add_argument("--section-target", action="append", default=[],
                        metavar="SECTION+OFFSET=SYMBOL",
                        help="rebind an embedded section-relative R_MIPS_26 target to a named symbol")
    parser.add_argument("--relocation-symbol", action="append", default=[],
                        metavar="OFFSET=SYMBOL",
                        help="rebind a relocation at an object .text offset to a named target symbol")
    args = parser.parse_args()
    section_targets = {}
    for item in args.section_target:
        source, separator, name = item.partition("=")
        section_name, plus, offset = source.partition("+")
        if (not separator or not plus or not section_name.startswith(".")
                or not name or not name.replace("_", "").isalnum()):
            parser.error("--section-target expects SECTION+OFFSET=SYMBOL")
        try:
            address = int(offset, 0)
        except ValueError:
            parser.error(f"invalid section offset in {item!r}")
        key = (section_name, address)
        if address < 0 or key in section_targets:
            parser.error(f"invalid or duplicate section offset in {item!r}")
        section_targets[key] = name
    relocation_symbol_overrides = {}
    for item in args.relocation_symbol:
        offset_text, separator, name = item.partition("=")
        if not separator or not name or not name.replace("_", "").isalnum():
            parser.error("--relocation-symbol expects OFFSET=SYMBOL")
        try:
            offset = int(offset_text, 0)
        except ValueError:
            parser.error(f"invalid relocation offset in {item!r}")
        if offset < 0 or offset in relocation_symbol_overrides:
            parser.error(f"invalid or duplicate relocation offset in {item!r}")
        relocation_symbol_overrides[offset] = name
    object_bytes, evidence = extract(args.object, args.symbol, section_targets,
                                     relocation_symbol_overrides)
    evidence["section_target_overrides"] = {
        f"{section}+0x{offset:X}": name
        for (section, offset), name in section_targets.items()}
    evidence["relocation_symbol_overrides"] = {
        f"0x{offset:X}": name for offset, name in relocation_symbol_overrides.items()}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(object_bytes)
    if args.evidence:
        args.evidence.parent.mkdir(parents=True, exist_ok=True)
        args.evidence.write_text(json.dumps(evidence, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(evidence, indent=2))


if __name__ == "__main__":
    main()
