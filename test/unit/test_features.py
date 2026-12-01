"""Static locals, bool normalisation, scanf at EOF: the parts that need no parser.

The C-level behaviour is covered by test/regression/{static_locals,bool_normalise,scanf_eof_loop,scanf_pairs}.c.
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
for sub in ("src", "tools", "test/unit"):
    sys.path.insert(0, str(ROOT / sub))

from phase3_intermediate_code.tac import Instr as I, IRModule, format_module  # noqa: E402
from phase3_intermediate_code.tac_interpreter import run_ir  # noqa: E402
from phase3_intermediate_code.type_system import BOOL, INT, CHAR, promote  # noqa: E402
from phase3_intermediate_code.semantic_analyzer import convert_const  # noqa: E402
from phase3_intermediate_code.symbol_table import Symbol, SymbolTable  # noqa: E402
from phase4_optimization_codegen.mips_generator import generate_mips  # noqa: E402
from test_regalloc import fn  # noqa: E402
import mini_mips  # noqa: E402


def test_bool_is_an_int_that_converts_to_zero_or_one():
    assert BOOL == INT and hash(BOOL) == hash(INT) and BOOL.is_bool and not INT.is_bool
    assert promote(BOOL) is INT and promote(CHAR) is INT
    assert [convert_const(v, BOOL) for v in (5, 0, -3, 0.5, 0.0)] == [1, 0, 1, 1, 0]
    assert convert_const(5, INT) == 5


def test_static_locals_get_unique_data_names_and_no_frame_slot():
    t = SymbolTable()
    t.begin_function(Symbol("f", "func", INT))
    a = Symbol("n", "var", INT, storage="static")
    b = Symbol("n", "var", INT)
    t.declare(a)
    t.allocate(a)
    t.push()
    t.declare(b)
    t.allocate(b)
    c = Symbol("n", "var", INT, storage="static")
    t.declare(c)
    t.allocate(c)
    assert (a.ir_name, c.ir_name) == ("f__n", "f__n_1"), (a.ir_name, c.ir_name)
    assert [g.ir_name for g in t.globals] == ["f__n", "f__n_1"]
    assert [v.ir_name for v in t._fn.locals] == ["n.1"] or [v.ir_name for v in t._fn.locals] == ["n"]
    assert len(t._fn.locals) == 1                       # only the ordinary local lives in the frame


def eof_loop():
    """while (!at_eof) { sum += read_int; n++ }; print sum; return n  (what scanf(...) == 1 lowers to)."""
    code = [I("copy", 0, None, "sum"), I("copy", 0, None, "n"), I("label", result="L1"),
            I("call", "at_eof", 0, "f"), I("if!=", "f", 0, "L2"), I("call", "read_int", 0, "x"),
            I("+", "sum", "x", "sum"), I("+", "n", 1, "n"), I("goto", result="L1"),
            I("label", result="L2"), I("param", "sum"), I("call", "print_int", 1, None), I("return", "n")]
    return IRModule(functions=[fn("main", [], "int", code, ints="sum n f x")])


def test_at_eof_interpreter_and_mips_agree():
    for stdin in (b"3 4\n5\n  10 20 30  \n", b"", b"  \n\n", b"7"):
        want = run_ir(format_module(eof_loop()), stdin=stdin)
        assert want[0] == str(sum(map(int, stdin.split()))).encode(), (stdin, want)
        assert want[1] == len(stdin.split()), (stdin, want)
        for level in (0, 1, 2):
            assert mini_mips.run(generate_mips(eof_loop(), level), stdin=stdin) == want, (stdin, level)
