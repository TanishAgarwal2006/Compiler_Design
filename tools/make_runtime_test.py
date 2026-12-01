#!/usr/bin/env python3
"""Build the runtime harnesses: test/runtime/NAME.{s,in,expected}.

Each .s is a tiny `main:` body + RUNTIME_DATA + RUNTIME_ASM taken straight from
mips_runtime.py, so a harness can never drift from the module. Expected output
is computed here in Python (never typed by hand): "%f" of float32-rounded values.
"""
import pathlib
import random
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "src"))
from phase4_optimization_codegen.mips_runtime import RUNTIME_ASM, RUNTIME_DATA  # noqa: E402

OUT = ROOT / "test" / "runtime"
NL = "li $a0,10\nli $v0,11\nsyscall\n"
INT_NL = "move $a0,$v0\nli $v0,1\nsyscall\n" + NL          # print $v0, newline
FLT_NL = "mov.s $f12,$f0\njal __print_float\n" + NL        # print $f0, newline


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def bits(x):
    return struct.unpack("<I", struct.pack("<f", x))[0]


def wrap32(n):
    return (n + 2**31) % 2**32 - 2**31


def fmt(x):
    return "%f" % f32(x)


def repeat(call, post, n):
    return f"jal {call}\n{post}" * n


def float_cases():
    """(name, stdin, body, expected) for print_float / read_float."""
    vals = [0.0078125, 0.0234375, -0.0, 16777216.0, 1e10, 0.1, 1.5, 1e-7, 0.9999995,
            -9.9999995, 3.4e38, 2147483648.0, 123456789.0, 1e15, 8388607.5, 2.5e-3]
    specials = [float("inf"), float("-inf"), float("nan")]
    body = "".join(f"li $t8,{bits(v):#x}\nmtc1 $t8,$f12\njal __print_float\n{NL}" for v in vals + specials)
    exp = "".join(fmt(v) + "\n" for v in vals + specials)
    toks = "3.25 -0.5 1e2 .5 1e-2 2.5E+3 -0 123456.789 0.1 7. +4.5e1 1e999 1e-999"
    rd = repeat("__read_float", FLT_NL, len(toks.split()))
    rexp = "".join(fmt(float(t)) + "\n" if abs(float(t)) < 1e300 else
                   ("inf\n" if float(t) > 1 else "0.000000\n") for t in toks.split())
    rnd = random.Random(11)
    fz = [struct.unpack("<f", struct.pack("<I", rnd.getrandbits(32)))[0] for _ in range(150)]
    fz = [v for v in fz if v == v and abs(v) != float("inf")]
    fz += [rnd.uniform(-1000, 1000) for _ in range(100)] + [k / 64 for k in range(-40, 40)]
    fbody = "".join(f"li $t8,{bits(v):#x}\nmtc1 $t8,$f12\njal __print_float\n{NL}" for v in fz)
    toks_z = ["%.*g" % (rnd.randint(1, 9), rnd.uniform(-1e4, 1e4) * 10 ** rnd.randint(-8, 8)) for _ in range(120)]
    zbody = repeat("__read_float", FLT_NL, len(toks_z))
    zexp = "".join(fmt(float(t)) + "\n" for t in toks_z)
    return [("print_float_fuzz", "", fbody, "".join(fmt(v) + "\n" for v in fz)),
            ("read_float_fuzz", "\n".join(toks_z) + "\n", zbody, zexp),
            ("print_float", "", body, exp), ("read_float", toks + "\n", rd, rexp.replace("-0.000000", "-0.000000")),
            ("read_float_eof", "", repeat("__read_float", FLT_NL, 2), "0.000000\n" * 2)]


def int_cases():
    """(name, stdin, body, expected) for read_int / read_char / atoi / print_pad."""
    nums = ["12", "-7", "+5", "-0", "2147483647", "2147483648", "-2147483649", "99999999999"]
    src = "12 -7\n  +5\n-0 2147483647 2147483648 -2147483649\n99999999999"
    cases = [("read_int", src, repeat("__read_int", INT_NL, len(nums)),
              "".join(f"{wrap32(int(n))}\n" for n in nums))]
    digits = "1" * 300 + " 5"            # number straddles the 255-byte input chunk
    cases.append(("read_int_long", digits, repeat("__read_int", INT_NL, 2),
                  f"{wrap32(int('1' * 300))}\n5\n"))
    cases.append(("read_int_eof", "", repeat("__read_int", INT_NL, 2), "0\n0\n"))
    cases.append(("read_int_nodigits", "x 9", repeat("__read_int", INT_NL, 2) + "jal __read_char\n" + INT_NL,
                  "0\n0\n120\n"))
    cases.append(("at_eof", "  7 \n", repeat("__at_eof", INT_NL, 1) + "jal __read_int\n" + INT_NL + repeat("__at_eof", INT_NL, 2),
                  "0\n7\n1\n1\n"))
    cases.append(("at_eof_empty", "", repeat("__at_eof", INT_NL, 1), "1\n"))
    cases.append(("read_char", "ab\nc", repeat("__read_char", INT_NL, 6), "97\n98\n10\n99\n-1\n-1\n"))
    cases.append(("read_char_after_int", "42\nz", "jal __read_int\n" + INT_NL + repeat("__read_char", INT_NL, 2),
                  "42\n10\n122\n"))
    strs = ["  -42x", "123", "+7", "", "abc", "\\t\\n 9z", "2147483648", "-"]
    body = "".join(f"la $a0,at{i}\njal __atoi\n{INT_NL}" for i in range(len(strs)))
    data = "".join(f'at{i}: .asciiz "{s}"\n' for i, s in enumerate(strs))
    vals = [-42, 123, 7, 0, 0, 9, wrap32(2147483648), 0]
    cases.append(("atoi", "", body, "".join(f"{v}\n" for v in vals), data))
    pads = [(7, 3), (123456789, 9), (0, 1), (5, 0), (1234, 2), (0, 9)]
    body = "".join(f"li $a0,{v}\nli $a1,{w}\njal __print_pad\n{NL}" for v, w in pads)
    exp = "".join((str(v).zfill(w)[-w:] if w else "") + "\n" for v, w in pads)
    cases.append(("print_pad", "", body, exp))
    return cases


def str_cases():
    """(name, stdin, body, expected, data) for read_str."""
    show = "la $a0,tbuf\njal __read_str\nla $a0,tbuf\nli $v0,4\nsyscall\n" + NL
    src = "hello  wor\nld   \n x"
    toks = src.split() + [""]
    big = "ab" * 300                      # longer than the 255-byte input chunk
    long_show = show.replace("tbuf", "lbuf")
    return [("read_str_long", "  " + big + " x\n", long_show * 2, big + "\nx\n", "lbuf: .space 700\n"),
            ("read_str", src, show * len(toks), "".join(t + "\n" for t in toks), "tbuf: .space 64\n"),
            ("read_str_empty", "", show, "\n", "tbuf: .space 64\n")]


def build(name, stdin, body, expected, data=""):
    """Write NAME.s / NAME.in / NAME.expected."""
    prog = (f"# runtime harness {name} (generated by tools/make_runtime_test.py)\n        .data\n"
            f"{RUNTIME_DATA}{data}        .text\n        .globl main\nmain:\n{body}"
            f"        li $a0,0\n        li $v0,17\n        syscall\n{RUNTIME_ASM}")
    (OUT / f"{name}.s").write_text(prog)
    (OUT / f"{name}.in").write_text(stdin)
    (OUT / f"{name}.expected").write_text(expected)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for case in float_cases() + int_cases() + str_cases():
        build(*case)
    print("wrote", len(list(OUT.glob("*.s"))), "harnesses to", OUT)


if __name__ == "__main__":
    main()
