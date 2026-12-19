"""Resolve the headers one compile unit needs.

Quote includes are looked up next to the including file, then next to the source file,
then in include/; angle includes come only from include/libc/ (small headers written for
this project, never the host's C library). Every compile gets exactly the headers this
returns, copied next to its source, so nothing ambient leaks into a build.
"""
from __future__ import annotations

import posixpath
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = ROOT / "include"
LIBC = INCLUDE / "libc"


def header_dependencies(text: str, source: Path) -> dict[str, Path]:
    """Map each include name a unit uses (as written) to the file it resolves to."""
    found: dict[str, Path] = {}
    visited: set[tuple[Path, str]] = set()

    def visit(contents: str, local: Path, remote_parent: str) -> None:
        contents = re.sub(r"/\*.*?\*/|//[^\n]*", "", contents, flags=re.S)
        for line in contents.splitlines():
            directive = re.match(r"\s*#\s*include\s+(.+)", line)
            if not directive:
                continue
            literal = re.fullmatch(r'([<"])([^>"\n]+)[>"]\s*', directive[1])
            if not literal:
                raise ValueError(f"include must name a file literally: {local}: {line}")
            kind, name = literal.groups()
            choices = ([local.parent / name, source.parent / name, INCLUDE / name, LIBC / name]
                       if kind == '"' else [LIBC / name])
            target = next((p.resolve() for p in choices if p.is_file()), None)
            if target is None:
                raise ValueError(f"unresolved include {name!r} from {local}")
            remote = posixpath.normpath(posixpath.join(remote_parent, name)) if kind == '"' else name
            if remote.startswith("../") or remote.startswith("/") or "\\" in remote:
                raise ValueError(f"include escapes the compile directory: {name!r}")
            previous = found.get(remote)
            if previous is not None and previous.read_bytes() != target.read_bytes():
                raise ValueError(f"two different headers named {remote}")
            found[remote] = target
            if (target, remote) not in visited:
                visited.add((target, remote))
                visit(target.read_text(encoding="utf-8-sig"), target, posixpath.dirname(remote))

    visit(text, source, "")
    return found
