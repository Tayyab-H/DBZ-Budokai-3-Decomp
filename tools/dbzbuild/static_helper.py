"""One explicit file-static compiler context for a new acceptance candidate.

The context helper has a normal, already accepted plan entry. Compile the two
definitions together, extract only the candidate for placement, and bind its
real calls to that incumbent entry. The context copy is never linked or credited.
"""
from __future__ import annotations

import re
import struct
from collections import Counter
from pathlib import Path


def _identifier(value):
    return isinstance(value, str) and re.fullmatch(r"[A-Za-z_]\w*", value, re.ASCII)


def plan_owner(plan, group):
    """Check that an opt-in group keeps the single incumbent address/source owner."""
    keep = group.get("static_helper")
    names = group.get("functions")
    if not (isinstance(keep, dict) and set(keep) == {"address", "name"}
            and isinstance(names, list) and len(names) == 1 and _identifier(names[0])
            and _identifier(keep["name"]) and names[0] != keep["name"]
            and isinstance(keep["address"], str) and re.fullmatch("0x[0-9A-F]{8}", keep["address"])
            and group.get("retain_static_definitions") is True and group.get("whole_source") is True
            and not group.get("inline_static_definitions")):
        raise ValueError("static helper requires exactly one candidate and one retained incumbent")
    occurrences = [f for f in plan["functions"] if f["name"] == keep["name"]
                   or int(f["address"], 16) == int(keep["address"], 16)]
    if len(occurrences) != 1:
        raise ValueError("static helper must keep exactly one independently planned owner")
    owner = occurrences[0]
    source = owner.get("source_file")
    if (owner["name"] != keep["name"] or int(owner["address"], 16) != int(keep["address"], 16)
            or not source or owner.get("library_object")
            or Path(source).as_posix().casefold() == Path(group["source_file"]).as_posix().casefold()):
        raise ValueError("static helper must remain linked from its accepted source and retail address")
    return owner


def check_source(text, candidate, helper, parse):
    """Only the two named definitions may be compiled by this narrow opt-in."""
    found = parse(text)
    if Counter(name for name, _, _ in found) != Counter([candidate, helper]):
        raise ValueError("static helper unit needs exactly one candidate and one helper definition")
    for name, start, end in found:
        line = text[start:text.index("{", start, end)]
        is_static = re.match(r"\s*static\b", line) is not None
        if is_static != (name == helper):
            raise ValueError("only the retained helper must be file-static")


def compiled_targets(raw, candidate, helper):
    """Require precisely one emitted global and one local definition, at disjoint offsets."""
    from .objparse import parse_object

    sections, symbols, _ = parse_object(raw)
    defs = [s for s in symbols if (s["info"] & 0xF) == 2 and s["shndx"] != 0 and s["size"] > 0]
    if (Counter(s["name"] for s in defs) != Counter([candidate, helper])
            or any(sections[s["shndx"]]["name"] != ".text" for s in defs)
            or any(s["info"] >> 4 != int(s["name"] == candidate) for s in defs)):
        raise ValueError("static helper unit did not emit exactly one global candidate and one local helper")
    first, second = sorted(defs, key=lambda s: s["value"])
    if first["shndx"] == second["shndx"] and first["value"] + first["size"] > second["value"]:
        raise ValueError("static helper and candidate have overlapping object bodies")
    # MWCC may put each function in its own section both named .text and starting at 0.
    # Named relocations still identify the correct helper; never guess a section-only target.
    offsets = Counter(s["value"] for s in defs)
    return {(".text", s["value"]): s["name"] for s in defs if offsets[s["value"]] == 1}


def check_calls(evidence, code, at, helper, helper_address):
    refs = [r for r in evidence["relocations"] if r["link_symbol"] == helper]
    if not refs:
        raise ValueError("extracted candidate has no actual relocation to the reviewed static helper")
    seen = set()
    for r in refs:
        off = int(r["offset"], 16)
        if r["type"] != 4 or off % 4 or not 0 <= off <= len(code) - 4 or off in seen:
            raise ValueError("static helper context supports distinct stock direct calls only")
        seen.add(off)
        w, = struct.unpack_from("<I", code, off)
        dest = ((at + off + 4) & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
        if (w >> 26 not in (2, 3) or dest != helper_address
                or int(r["implicit_addend_word"], 16) & 0x03FFFFFF):
            raise ValueError("static helper call disagrees with its original retail address")
    return len(refs)
