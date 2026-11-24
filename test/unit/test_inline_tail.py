"""Inlining of small functions and self tail calls at -O2.

Hand-built IR, compared with the unoptimised program in the TAC interpreter and, via
tools/mini_mips.py, as MIPS at -O2. Also checks that the transformations really happened.
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
for sub in ("src", "tools", "test/unit"):
    sys.path.insert(0, str(ROOT / sub))

from phase3_intermediate_code.tac import Instr as I, IRFunction, IRModule, IRVar, format_module  # noqa: E402
from phase3_intermediate_code.tac_interpreter import run_ir  # noqa: E402
from phase4_optimization_codegen.mips_generator import generate_mips  # noqa: E402
from phase4_optimization_codegen.optimizer import COUNTERS, optimize  # noqa: E402
from test_regalloc import fn  # noqa: E402
import mini_mips  # noqa: E402


def program():
    sq = fn("sq", [("x", "int")], "int", [I("*", "x", "x", "t1"), I("return", "t1")], ints="t1")
    absd = fn("absd", [("a", "int"), ("b", "int")], "int", [
        I("-", "a", "b", "d"), I("if>=", "d", 0, "L10"), I("neg", "d", None, "d"), I("label", result="L10"),
        I("return", "d")], ints="d")
    fact = fn("fact", [("n", "int"), ("acc", "int")], "int", [
        I("if>", "n", 1, "L20"), I("return", "acc"), I("label", result="L20"), I("-", "n", 1, "t1"),
        I("*", "acc", "n", "t2"), I("param", "t1"), I("param", "t2"), I("call", "fact", 2, "t3"),
        I("return", "t3")], ints="t1 t2 t3")
    swp = fn("swp", [("a", "int"), ("b", "int"), ("k", "int")], "int", [      # arguments read the parameters being replaced
        I("if>", "k", 0, "L40"), I("*", "a", 10, "t1"), I("+", "t1", "b", "t2"), I("return", "t2"), I("label", result="L40"),
        I("-", "k", 1, "t3"), I("param", "b"), I("param", "a"), I("param", "t3"), I("call", "swp", 3, "t4"),
        I("return", "t4")], ints="t1 t2 t3 t4")
    summ = IRFunction("summ", [IRVar("a", "int", (None,)), IRVar("i", "int"), IRVar("n", "int"), IRVar("s", "int")], "int")
    summ.temps = {k: "int" for k in ("o", "v", "s2", "i2", "t")}
    summ.code = [I("if>=", "i", "n", "L30"), I("*", "i", 4, "o"), I("load", "a", "o", "v"), I("+", "s", "v", "s2"),
                 I("+", "i", 1, "i2"), I("param", "a"), I("param", "i2"), I("param", "n"), I("param", "s2"),
                 I("call", "summ", 4, "t"), I("return", "t"), I("label", result="L30"), I("return", "s")]
    main = IRFunction("main", [], "int", [IRVar("arr", "int", (5,)), IRVar("i", "int")])
    main.temps = {k: "int" for k in ("r1", "r2", "r3", "r4", "r5")}
    code = [I("store", k + 1, k * 4, "arr") for k in range(5)]
    code += [I("param", 7), I("call", "sq", 1, "r1"), I("param", "r1"), I("call", "print_int", 1, None),
             I("copy", 0, None, "i"), I("label", result="LH"), I("if>=", "i", 4, "LX"),
             I("param", "i"), I("param", 2), I("call", "absd", 2, "r2"), I("param", "r2"), I("call", "print_int", 1, None),
             I("+", "i", 1, "i"), I("goto", result="LH"), I("label", result="LX"),
             I("param", 5), I("param", 1), I("call", "fact", 2, "r3"), I("param", "r3"), I("call", "print_int", 1, None),
             I("param", "arr"), I("param", 0), I("param", 5), I("param", 0), I("call", "summ", 4, "r4"),
             I("param", "r4"), I("call", "print_int", 1, None),
             I("param", 1), I("param", 2), I("param", 3), I("call", "swp", 3, "r5"), I("param", "r5"),
             I("call", "print_int", 1, None), I("return", 0)]
    main.code = code
    return IRModule(functions=[sq, absd, fact, swp, summ, main])


def test_inline_and_tail_calls_keep_the_output():
    want, _ = run_ir(format_module(program()))
    assert want == b"49" + b"2101" + b"120" + b"15" + b"21", want
    m, stats = program(), {}
    optimize(m, 2, stats)
    assert run_ir(format_module(m))[0] == want
    assert stats["inlined"] >= 2 and stats["tail_calls"] == 3, stats
    by = {f.name: f for f in m.functions}
    assert not any(i.op == "call" and i.arg1 == "sq" for i in by["main"].code), "sq should be inlined"
    assert not any(i.op == "call" and i.arg1 == "fact" for i in by["fact"].code), "fact is a loop now"
    assert not any(i.op == "call" and i.arg1 == "summ" for i in by["summ"].code), "summ is a loop now"
    assert by["summ"].code[0].op == "label"
    assert set(COUNTERS) >= {"inlined", "tail_calls"}
    for level in (1, 2):
        m = program()
        optimize(m, level)
        assert mini_mips.run(generate_mips(m, level))[0] == want, level


def test_levels_below_two_do_not_inline():
    stats = {}
    optimize(program(), 1, stats)
    assert stats["inlined"] == 0 and stats["tail_calls"] == 0
