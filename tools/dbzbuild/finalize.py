"""Turn the linked ELF into the shipped executable layout (the retail strip step).

The retail executable is the linker's output after a strip step: the symbol and string tables
are empty, the loadable sections have lost their names, and the file holds exactly

  0x00    ELF header (from the link: entry point, flags)
  0x34    two program headers: the loadable image, then an empty RW segment at the end of
          the image's memory (vaddr = image vaddr + memsz, align 16)
  0x80    the loadable image (the link's file-backed bytes)
  then    .shstrtab, .comment, .reginfo (4-aligned), section headers (4-aligned)

While part of the image is still copied from the original executable, .reginfo's register
masks are completed from it (code copied as bytes declares no registers to the linker).
"""
from __future__ import annotations

import struct

SHSTRTAB = b"\0.shstrtab\0.strtab\0.symtab\0.comment\0.reginfo\0"
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_MIPS_REGINFO = 1, 2, 3, 0x70000006


def sections(d: bytes) -> dict[str, tuple]:
    e = struct.unpack_from("<16sHHIIIIIHHHHHH", d, 0)
    shoff, shnum, shstrndx = e[6], e[12], e[13]
    shs = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    names = shs[shstrndx][4]
    return {d[names + s[0]:].split(b"\0")[0].decode(): s for s in shs}


def merge_reginfo(linked: bytes, reference: bytes) -> tuple[bytes, int]:
    """.reginfo for the output and the number of mask bits taken from the reference.

    The linker ORs the register-usage masks of its input objects. Code still linked from
    original-byte fallback objects declares no registers, so until every function is compiled
    the link's masks are a subset of the original's; the missing bits are filled from the
    reference (the same fallback provenance as those bytes). A link bit the original lacks, or
    a different gp value, is a real difference and stops the build."""
    link = struct.unpack("<5Ii", linked)
    ref = struct.unpack("<5Ii", reference)
    if link[5] != ref[5]:
        raise SystemExit(f".reginfo gp 0x{link[5]:08X} differs from the original 0x{ref[5]:08X}")
    extra = [a & ~b for a, b in zip(link[:5], ref[:5])]
    if any(extra):
        raise SystemExit(f".reginfo uses registers the original never did: {[hex(x) for x in extra]}")
    filled = sum(bin(b & ~a).count("1") for a, b in zip(link[:5], ref[:5]))
    return struct.pack("<5Ii", *(a | b for a, b in zip(link[:5], ref[:5])), link[5]), filled


def reference_reginfo(ref: bytes) -> bytes:
    s = sections(ref)[".reginfo"]
    return ref[s[4]:s[4] + s[5]]


def finalize(linked: bytes, reference: bytes | None = None) -> tuple[bytes, int]:
    ident, typ, mach, ver, entry, phoff, shoff, flags, ehsize, phentsize, phnum, shentsize, shnum, shstrndx = \
        struct.unpack_from("<16sHHIIIIIHHHHHH", linked, 0)
    loads = [struct.unpack_from("<8I", linked, phoff + 32 * i) for i in range(phnum)]
    loads = [p for p in loads if p[0] == 1 and p[4]]
    if len(loads) != 1:
        raise SystemExit(f"expected one file-backed load segment, found {len(loads)}")
    _, seg_off, vaddr, paddr, filesz, memsz, seg_flags, seg_align = loads[0]
    image = linked[seg_off:seg_off + filesz]
    secs = sections(linked)
    comment = linked[secs[".comment"][4]:secs[".comment"][4] + secs[".comment"][5]]
    reginfo = linked[secs[".reginfo"][4]:secs[".reginfo"][4] + secs[".reginfo"][5]]
    filled = 0
    if reference is not None:
        reginfo, filled = merge_reginfo(reginfo, reference_reginfo(reference))

    image_off = 0x80
    tail_off = image_off + filesz                      # empty segment and .shstrtab start here
    comment_off = tail_off + len(SHSTRTAB)
    reginfo_off = (comment_off + len(comment) + 3) & ~3
    sh_off = (reginfo_off + len(reginfo) + 3) & ~3
    name = {n: SHSTRTAB.index(b"\0" + n.encode() + b"\0") + 1 for n in
            (".shstrtab", ".strtab", ".symtab", ".comment", ".reginfo")}
    end_vaddr = vaddr + memsz
    shdrs = [
        (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (name[".shstrtab"], SHT_STRTAB, 0, 0, tail_off, len(SHSTRTAB), 0, 0, 1, 1),
        (name[".strtab"], SHT_STRTAB, 0, 0, 0, 0, 0, 0, 1, 1),
        (name[".symtab"], SHT_SYMTAB, 0, 0, 0, 0, 2, 0, 1, 16),
        (0, SHT_PROGBITS, 7, vaddr, image_off, filesz, 0, 0, seg_align, 1),
        (0, SHT_PROGBITS, 3, end_vaddr, tail_off, 0, 0, 0, 16, 1),
        (name[".comment"], SHT_PROGBITS, 0, 0, comment_off, len(comment), 0, 0, 1, 1),
        (name[".reginfo"], SHT_MIPS_REGINFO, 0, 0, reginfo_off, len(reginfo), 0, 0, 4, 1),
    ]
    out = bytearray(sh_off + 40 * len(shdrs))
    struct.pack_into("<16sHHIIIIIHHHHHH", out, 0, ident, typ, mach, ver, entry, 0x34, sh_off, flags,
                     52, 32, 2, 40, len(shdrs), 1)
    struct.pack_into("<8I", out, 0x34, 1, image_off, vaddr, paddr, filesz, memsz, seg_flags, seg_align)
    struct.pack_into("<8I", out, 0x54, 1, tail_off, end_vaddr, end_vaddr, 0, 0, 6, 16)
    out[image_off:tail_off] = image
    out[tail_off:comment_off] = SHSTRTAB
    out[comment_off:comment_off + len(comment)] = comment
    out[reginfo_off:reginfo_off + len(reginfo)] = reginfo
    for i, s in enumerate(shdrs):
        struct.pack_into("<10I", out, sh_off + 40 * i, *s)
    return bytes(out), filled


