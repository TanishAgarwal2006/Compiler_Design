"""Exit, sqrt and fabs intrinsics agree between the TAC interpreter and the generated MIPS.

Hand-built IR, so no parser is needed; the C-level builtins (putchar getchar puts abs exit sqrtf fabsf ...)
are exercised by test/regression/builtins_io.c, abs_exit.c and math_builtins.c.
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
for sub in ("src", "tools", "test/unit"):
    sys.path.insert(0, str(ROOT / sub))

from phase3_intermediate_code.tac import Instr as I, IRModule, format_module  # noqa: E402
from phase3_intermediate_code.tac_interpreter import run_ir  # noqa: E402
from phase4_optimization_codegen.mips_generator import generate_mips  # noqa: E402
from test_regalloc import fn  # noqa: E402
import mini_mips  # noqa: E402


def program():
    code = [I("copy", 2.25, None, "x"), I("param", "x"), I("call", "sqrt", 1, "r"), I("param", "r"),
            I("call", "print_float", 1, None), I("copy", -3.5, None, "y"), I("param", "y"),
            I("call", "fabs", 1, "z"), I("param", "z"), I("call", "print_float", 1, None),
            I("param", 65), I("call", "print_char", 1, None), I("param", 3), I("call", "exit", 1, None),
            I("param", 66), I("call", "print_char", 1, None), I("return", 0)]
    return IRModule(functions=[fn("main", [], "int", code, ints="", floats="x r y z")])


def test_exit_sqrt_fabs_interpreter_and_mips_agree():
    want = run_ir(format_module(program()))
    assert want == (b"1.5000003.500000A", 3), want            # exit stops before the 'B'
    for level in (0, 1, 2):
        assert mini_mips.run(generate_mips(program(), level)) == want, level
