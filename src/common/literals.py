"""
Literal helpers for the semantic and TAC phases.

The lexer keeps character and string literals as raw source text, quotes and
escape sequences included (for example ``'\\n'`` or ``"hi\\n"``); integer,
float and bool literals arrive already converted by the parser. Later phases
need real values, so this module turns literal text into numbers and bytes.

Escapes accepted for characters match the lexer: n r t b f v 0 a \\ ' ".
Strings additionally accept ``\\xHH`` and octal ``\\ooo`` escapes. An unknown
escape inside a string keeps the escaped character (as C compilers do after a
warning) instead of failing.
"""
from typing import Any

SIMPLE_ESCAPES = {
    "n": 10, "r": 13, "t": 9, "b": 8, "f": 12, "v": 11,
    "a": 7, "0": 0, "\\": 92, "'": 39, '"': 34,
}


def char_value(text: str) -> int:
    """Return the integer code of a character literal such as ``'a'`` or ``'\\n'``."""
    if len(text) < 3 or text[0] != "'" or text[-1] != "'":
        raise ValueError(f"not a character literal: {text!r}")
    inner = text[1:-1]
    if inner.startswith("\\"):
        if len(inner) != 2 or inner[1] not in SIMPLE_ESCAPES:
            raise ValueError(f"invalid escape in character literal: {text!r}")
        return SIMPLE_ESCAPES[inner[1]]
    if len(inner) != 1:
        raise ValueError(f"multi-character constant: {text!r}")
    return ord(inner)


def string_bytes(text: str) -> bytes:
    """Return the bytes of a string literal (no trailing NUL) with escapes resolved."""
    if len(text) < 2 or text[0] != '"' or text[-1] != '"':
        raise ValueError(f"not a string literal: {text!r}")
    inner = text[1:-1]
    out = bytearray()
    i = 0
    while i < len(inner):
        ch = inner[i]
        if ch != "\\":
            out += ch.encode("utf-8")
            i += 1
            continue
        i += 1
        if i >= len(inner):
            raise ValueError(f"dangling backslash in string literal: {text!r}")
        esc = inner[i]
        if esc == "x":
            j = i + 1
            while j < len(inner) and j < i + 3 and inner[j] in "0123456789abcdefABCDEF":
                j += 1
            if j == i + 1:
                raise ValueError(f"\\x with no hex digits in string literal: {text!r}")
            out.append(int(inner[i + 1:j], 16) & 0xFF)
            i = j
        elif esc in "01234567":
            j = i
            while j < len(inner) and j < i + 3 and inner[j] in "01234567":
                j += 1
            out.append(int(inner[i:j], 8) & 0xFF)
            i = j
        elif esc in SIMPLE_ESCAPES:
            out.append(SIMPLE_ESCAPES[esc])
            i += 1
        else:
            out += esc.encode("utf-8")
            i += 1
    return bytes(out)


def literal_value(node: Any) -> Any:
    """Return the Python value of a ``Literal`` AST node.

    int -> int, float -> float, char -> int code, bool -> 0 or 1,
    string -> bytes (without the terminating NUL).
    """
    kind = node.literal_type
    if kind == "int":
        return int(node.value)
    if kind == "float":
        return float(node.value)
    if kind == "char":
        return char_value(node.value)
    if kind == "bool":
        return 1 if str(node.value) == "true" else 0
    if kind == "string":
        return string_bytes(node.value)
    raise ValueError(f"unknown literal type: {kind!r}")
