"""Minimal ELF32 little-endian relocatable-object parser."""
from __future__ import annotations

import struct


def parse_object(data: bytes):
    """Return (sections, symbols, relocs_by_section) for an ELF32 LE relocatable."""
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = []
    for i in range(shnum):
        name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
            "<10I", data, shoff + i * shentsize)
        secs.append({"name_off": name, "type": typ, "offset": off, "size": size, "link": link,
                     "info": info, "align": align, "entsize": entsize, "index": i})
    shstr = secs[shstrndx]
    for s in secs:
        o = shstr["offset"] + s["name_off"]
        s["name"] = data[o:data.index(b"\0", o)].decode("latin-1")
    syms = []
    relocs: dict[int, list] = {}
    for s in secs:
        if s["type"] == 2:
            strs = secs[s["link"]]
            for off in range(s["offset"], s["offset"] + s["size"], 16):
                n, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", data, off)
                o = strs["offset"] + n
                syms.append({"name": data[o:data.index(b"\0", o)].decode("latin-1"),
                             "value": value, "size": size, "info": info, "shndx": shndx})
    for s in secs:
        if s["type"] == 9:
            lst = relocs.setdefault(s["info"], [])
            for off in range(s["offset"], s["offset"] + s["size"], 8):
                r_off, r_info = struct.unpack_from("<II", data, off)
                lst.append((r_off, r_info >> 8, r_info & 0xFF))
    return secs, syms, relocs
