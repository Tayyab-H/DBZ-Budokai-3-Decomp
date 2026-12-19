"""Cut one function's compile unit out of a C source file.

A function is compiled on its own: the other function definitions in its file become
declarations (static ones `extern`), `static inline` helpers stay definitions so they can
still be inlined, and file-scope macro invocations that would generate other functions are
dropped. Compile groups (config/build.json) keep several definitions together.
"""
from __future__ import annotations

import re
from pathlib import Path


def skip_c_lexeme(text: str, i: int) -> tuple[int, str | None]:
    if text.startswith("//", i):
        end = text.find("\n", i + 2)
        return (len(text) if end < 0 else end), "line"
    if text.startswith("/*", i):
        end = text.find("*/", i + 2)
        return (len(text) if end < 0 else end + 2), "block"
    if text[i] == '"':
        j = i + 1
        while j < len(text):
            if text[j] == "\\":
                j += 2
            elif text[j] == '"':
                return j + 1, "string"
            else:
                j += 1
        return len(text), "string"
    if text[i] == "'":
        j = i + 1
        while j < len(text):
            if text[j] == "\\":
                j += 2
            elif text[j] == "'":
                return j + 1, "char"
            else:
                j += 1
        return len(text), "char"
    return i, None


def top_level_functions(text: str) -> list[tuple[str, int, int]]:
    """Return (name, signature_start, end) for ordinary C function definitions."""
    result: list[tuple[str, int, int]] = []
    i = 0
    segment_start = 0
    depth = 0
    active_name: str | None = None
    active_start = 0
    while i < len(text):
        if text[i] == "#":
            line_start = text.rfind("\n", 0, i) + 1
            if not text[line_start:i].strip():
                # A continued macro can resemble a function declaration and
                # consume the following definition if it is parsed as C.
                while True:
                    line_end = text.find("\n", i)
                    if line_end < 0:
                        i = len(text)
                        break
                    logical_line = text[i:line_end].rstrip("\r")
                    i = line_end + 1
                    if not logical_line.rstrip().endswith("\\"):
                        break
                segment_start = i
                continue
        end, lexeme = skip_c_lexeme(text, i)
        if lexeme:
            i = end
            continue
        ch = text[i]
        if ch == "{" and depth == 0:
            declaration = text[segment_start:i]
            declaration_for_match = re.sub(
                r"/\*.*?\*/|//[^\n]*",
                lambda m: "".join("\n" if c == "\n" else " " for c in m.group()),
                declaration,
                flags=re.S,
            )
            match = re.search(
                r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*$", declaration_for_match, re.S)
            if match:
                active_name = match.group(1)
                # Include return/storage qualifiers on preceding lines. In
                # particular, a multiline asm declaration must not become C.
                first_token = re.search(r"\S", declaration_for_match)
                active_start = segment_start + first_token.start()
            depth = 1
        elif ch == "{" and depth:
            depth += 1
        elif ch == "}" and depth:
            depth -= 1
            if depth == 0:
                if active_name:
                    result.append((active_name, active_start, i + 1))
                active_name = None
                segment_start = i + 1
        elif ch == ";" and depth == 0:
            segment_start = i + 1
        i += 1
    return result


def function_generating_macros(text: str) -> set[str]:
    """Find file-scope macros whose invocations emit C function definitions."""
    lines = text.splitlines()
    result: set[str] = set()
    i = 0
    while i < len(lines):
        match = re.match(r"^[ \t]*#\s*define\s+([A-Za-z_]\w*)\s*\(", lines[i])
        if not match:
            i += 1
            continue
        name = match.group(1)
        definition = [lines[i]]
        while definition[-1].rstrip().endswith("\\") and i + 1 < len(lines):
            i += 1
            definition.append(lines[i])
        flattened = re.sub(r"\\\s*\n", " ", "\n".join(definition))
        if re.search(
                r"\b(?:void|char|short|int|long|float|double|u?int\d+_t|"
                r"[A-Za-z_]\w*(?:\s*\*)?)\s+[A-Za-z_]\w*\s*"
                r"\([^;{}]*\)\s*\{", flattened):
            result.add(name)
        i += 1
    return result


def strip_function_macro_invocations(fragment: str, macro_names: set[str]) -> str:
    """Drop file-scope calls to macros that materialize unselected functions."""
    if not macro_names:
        return fragment
    lines = fragment.splitlines(keepends=True)
    kept: list[str] = []
    i = 0
    while i < len(lines):
        if lines[i].lstrip().startswith("#"):
            while i < len(lines):
                kept.append(lines[i])
                continued = lines[i].rstrip().endswith("\\")
                i += 1
                if not continued:
                    break
            continue
        match = re.match(r"^[ \t]*([A-Za-z_]\w*)\s*\(", lines[i])
        if not match or match.group(1) not in macro_names:
            kept.append(lines[i])
            i += 1
            continue
        depth = 0
        started = False
        while i < len(lines):
            for char in lines[i]:
                if char == "(":
                    depth += 1
                    started = True
                elif char == ")" and started:
                    depth -= 1
            i += 1
            if started and depth <= 0:
                break
    return "".join(kept)


def source_fragment(source: Path, function_name: str, cache: dict[Path, tuple[str, list]],
                   *, included_functions: set[str] | None = None,
                   retain_static_definitions: bool = False,
                   inline_static_definitions: bool = False) -> tuple[str, str]:
    if source not in cache:
        text = source.read_text(encoding="utf-8-sig")
        cache[source] = (text, top_level_functions(text))
    text, functions = cache[source]
    selected = [entry for entry in functions if entry[0] == function_name]
    if len(selected) != 1 or not functions:
        raise ValueError(f"could not uniquely locate C definition {function_name} in {source}")
    body_starts = {
        name: text.find("{", start, end)
        for name, start, end in functions
    }
    if any(position < 0 for position in body_starts.values()):
        raise ValueError(f"could not find a function body in {source}")
    included = set(included_functions or ()) | {function_name}
    pieces = []
    cursor = 0
    strip_generated_macros = included_functions is None and not retain_static_definitions
    generated_macros = function_generating_macros(text) if strip_generated_macros else set()
    for name, start, end in functions:
        interstitial = text[cursor:start]
        if generated_macros:
            interstitial = strip_function_macro_invocations(interstitial, generated_macros)
        pieces.append(interstitial)
        body_start = body_starts[name]
        signature = text[start:body_start]
        is_static = bool(re.search(r"\bstatic\b", signature))
        # A static inline helper must stay a definition: as a declaration it would not be inlined.
        is_static_inline = is_static and bool(re.search(r"\binline\b", signature))
        if name in included or (retain_static_definitions and is_static) or is_static_inline:
            if inline_static_definitions and is_static and not re.search(r"\binline\b", signature):
                signature = re.sub(r"\bstatic\b", "static inline", signature, count=1)
            pieces.append(signature + text[body_start:end])
        else:
            signature = re.sub(r"^(\s*)static\s+", r"\1extern ", signature, count=1)
            pieces.append(signature.rstrip() + ";\n")
        cursor = end
    trailing = text[cursor:]
    if generated_macros:
        trailing = strip_function_macro_invocations(trailing, generated_macros)
    pieces.append(trailing)
    return "".join(pieces), text


