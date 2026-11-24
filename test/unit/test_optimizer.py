"""Ir_utils, each optimiser pass, and whole-program checks."""
import glob
import os
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
SRC = ROOT / "src"
if str(SRC) not in sys.path:
    sys.path.insert(0, str(SRC))

from common.errors import clear_errors, semantic_errors  # noqa: E402
from phase2_syntax_analysis.parser import parse_source  # noqa: E402
from phase3_intermediate_code.semantic_analyzer import analyze  # noqa: E402
from phase3_intermediate_code.ir_generator import generate  # noqa: E402
from phase3_intermediate_code.tac import (Instr, IRFunction, IRGlobal, IRModule,  # noqa: E402
                                          IRVar, format_instr, format_module)
from phase3_intermediate_code.tac_interpreter import run_ir  # noqa: E402
from phase4_optimization_codegen import optimizer as opt  # noqa: E402
from phase4_optimization_codegen.ir_utils import (FuncInfo, build_blocks, defs_uses,  # noqa: E402
                                                  dominators, find_loops, liveness,
                                                  loop_depths, lower_calls)

VALID = ROOT / "test" / "regression"


# ---------------------------------------------------------------------------
# helpers
# ---------------------------------------------------------------------------
def make(code, ints="abcdi", floats="", arrays=(), globals_=()):
    """One-function module built from Instr objects. Returns (module, func, info)."""
    f = IRFunction("f", [IRVar("a", "int")], "int")
    for n in ints:
        if n != "a":
            f.locals.append(IRVar(n, "int"))
    for n in floats:
        f.locals.append(IRVar(n, "float"))
    for n, t, dims in arrays:
        f.locals.append(IRVar(n, t, dims))
    f.code = code
    m = IRModule(globals=[IRGlobal(n, t) for n, t in globals_], functions=[f])
    return m, f, FuncInfo(m, f)


def text(code):
    return [format_instr(i).strip() if i.op != "label" else i.result + ":" for i in code]


def stats():
    return {name: 0 for name in opt.COUNTERS}


def build(src):
    clear_errors()
    ast = parse_source(src)
    assert ast is not None
    result = analyze(ast)
    assert not semantic_errors, semantic_errors
    return generate(ast, result)


def run_opt(code, level=1, **kw):
    m, f, info = make(code, **kw)
    opt.optimize(m, level)
    return text(f.code)


# ---------------------------------------------------------------------------
# ir_utils
# ---------------------------------------------------------------------------
LOOP = [Instr("copy", 0, None, "i"), Instr("label", result="L1"),
        Instr("if>=", "i", 10, "L2"), Instr(">", "i", 1, "b"),
        Instr("+", "i", 1, "i"), Instr("goto", result="L1"),
        Instr("label", result="L2"), Instr("return", "i")]


def test_blocks_and_edges():
    blocks = build_blocks(LOOP)
    assert [(b.start, b.end) for b in blocks] == [(0, 1), (1, 3), (3, 6), (6, 8)]
    assert blocks[1].succ == [3, 2] or sorted(blocks[1].succ) == [2, 3]
    assert sorted(blocks[1].pred) == [0, 2]


def test_liveness_and_defs_uses():
    m, f, info = make(LOOP)
    blocks = build_blocks(LOOP)
    live_in, live_out = liveness(blocks, LOOP, info)
    assert live_in[1] == {"i"} and live_in[0] == set()      # b is never read
    assert live_out[2] == {"i"}
    assert defs_uses(LOOP[3], info) == (["b"], ["i"])
    assert defs_uses(Instr("store", "a", 4, "c"), info) == ([], ["a", "c"])


def test_dominators_loops_depth():
    blocks = build_blocks(LOOP)
    dom = dominators(blocks)
    assert dom[2] == {0, 1, 2}
    loops = find_loops(blocks, dom)
    assert len(loops) == 1 and loops[0].header == 1 and loops[0].body == {1, 2}
    assert loop_depths(blocks, loops) == [0, 1, 1, 0]


def test_lower_calls_folds_params():
    code = [Instr("param", 1), Instr("param", "a"), Instr("call", "g", 2, "b"),
            Instr("call", "h", 0, None)]
    out = lower_calls(code)
    assert [(i.op, i.arg1, i.arg2, i.result) for i in out] == \
        [("call", "g", [1, "a"], "b"), ("call", "h", [], None)]
    assert code[2].arg2 == 2                        # input untouched
    m, f, info = make(out)
    assert defs_uses(out[0], info) == (["b"], ["a"])


# ---------------------------------------------------------------------------
# passes on small hand-made functions
# ---------------------------------------------------------------------------
def test_folding_and_propagation_chain():
    code = [Instr("copy", 2, None, "a"), Instr("*", "a", 3, "b"), Instr("+", "b", "a", "c"),
            Instr("return", "c")]
    assert run_opt(code) == ["return 8"]


def test_division_by_zero_is_not_folded():
    code = [Instr("/", 4, 0, "b"), Instr("return", "b")]
    assert run_opt(code) == ["b = 4 / 0", "return b"]


def test_identities_and_strength_reduction():
    code = [Instr("+", "d", 0, "b"), Instr("*", "b", 8, "c"), Instr("*", -1, "c", "d"),
            Instr("-", "d", "d", "i"), Instr("<<", "d", 40, "b"), Instr("return", "c")]
    m, f, info = make(code, ints="bcdi")
    st = stats()
    opt.local_opt(f, info, 1, st)
    assert text(f.code) == ["b = d", "c = d << 3", "d = - c", "i = 0", "b = d << 8",
                            "return c"]
    assert st["strength_reduced"] == 1


def test_float_identities_are_left_alone():
    code = [Instr("+f", "x", 0.0, "y"), Instr("return", "y")]
    m, f, info = make(code, ints="", floats="xy")
    f.ret = "float"
    opt.local_opt(f, info, 2, stats())
    assert text(f.code) == ["y = x +f 0.0", "return y"]


def test_constant_jump_decided_both_ways():
    code = [Instr("if<", 1, 2, "L1"), Instr("copy", 5, None, "b"), Instr("label", result="L1"),
            Instr("if>", 1, 2, "L2"), Instr("copy", 6, None, "c"), Instr("label", result="L2"),
            Instr("return", "c")]
    assert run_opt(code) == ["return 6"]


def test_cse_only_at_level_2_and_loads_die_on_store():
    code = [Instr("+", "a", "b", "c"), Instr("+", "b", "a", "d"), Instr("+", "c", "d", "i"),
            Instr("return", "i")]
    assert run_opt([Instr(i.op, i.arg1, i.arg2, i.result) for i in code], 1) == \
        ["c = a + b", "d = b + a", "i = c + d", "return i"]
    assert run_opt(code, 2) == ["c = a + b", "i = c + c", "return i"]
    loads = [Instr("load", "v", 0, "b"), Instr("store", 7, 0, "v"), Instr("load", "v", 0, "c"),
             Instr("+", "b", "c", "d"), Instr("return", "d")]
    out = run_opt(loads, 2, arrays=[("v", "int", (4,))])
    assert "c = v[0]" in out and out.count("b = v[0]") == 1


def test_cse_respects_redefinition_and_globals():
    code = [Instr("+", "a", "b", "c"), Instr("copy", 9, None, "a"), Instr("+", "a", "b", "d"),
            Instr("+", "c", "d", "i"), Instr("return", "i")]
    assert run_opt(code, 2) == ["c = a + b", "d = b + 9", "i = c + d", "return i"]
    code = [Instr("+", "g", 1, "b"), Instr("copy", 5, None, "g"), Instr("+", "g", 1, "c"),
            Instr("+", "b", "c", "d"), Instr("return", "d")]
    out = run_opt(code, 2, globals_=[("g", "int")])
    assert out.count("b = g + 1") == 1 and "c = 5 + 1" not in out and "return" in out[-1]


def test_global_const_prop_needs_dominance():
    ok = [Instr("copy", 4, None, "b"), Instr("if<", "a", 0, "L1"), Instr("+", "b", "a", "c"),
          Instr("label", result="L1"), Instr("return", "b")]
    assert "return 4" in run_opt(ok)
    bad = [Instr("if<", "a", 0, "L1"), Instr("copy", 4, None, "b"), Instr("label", result="L1"),
           Instr("return", "b")]
    assert run_opt(bad)[-1] == "return b"


def test_dce_keeps_calls_and_stores():
    code = [Instr("+", "a", 1, "b"), Instr("param", "a"), Instr("call", "print_int", 1, None),
            Instr("param", "a"), Instr("call", "f", 1, "c"), Instr("store", 1, 0, "v"),
            Instr("return", 0)]
    out = run_opt(code, arrays=[("v", "int", (2,))])
    assert out == ["param a", "call print_int, 1", "param a", "call f, 1", "v[0] = 1", "return 0"]


def test_cfg_cleanup():
    code = [Instr("goto", result="L1"), Instr("copy", 1, None, "b"), Instr("label", result="L1"),
            Instr("goto", result="L2"), Instr("label", result="L2"), Instr("return", "a")]
    assert run_opt(code) == ["return a"]
    thread = [Instr("if<", "a", 3, "L1"), Instr("return", 1), Instr("label", result="L1"),
              Instr("goto", result="L2"), Instr("label", result="L3"), Instr("return", 3),
              Instr("label", result="L2"), Instr("return", 2)]
    assert run_opt(thread) == ["if a < 3 goto L2", "return 1", "L2:", "return 2"]


def test_inverted_branch_only_for_ints():
    shape = [Instr("if<", "a", "b", "L1"), Instr("goto", result="L2"), Instr("label", result="L1"),
             Instr("return", 1), Instr("label", result="L2"), Instr("return", 2)]
    assert run_opt([Instr(i.op, i.arg1, i.arg2, i.result) for i in shape])[0] == "if a >= b goto L2"
    fl = [Instr("if<f", "x", "y", "L1"), Instr("goto", result="L2"), Instr("label", result="L1"),
          Instr("return", 1.0), Instr("label", result="L2"), Instr("return", 2.0)]
    m, f, info = make(fl, ints="", floats="xy")
    f.ret = "float"
    opt.simplify_cfg(f, stats())
    assert text(f.code)[0] == "if x <f y goto L1"


def hoist_loop(body, **kw):
    """Loop `i = 0; while (i < 10) { body; i++ }; return r`."""
    code = [Instr("copy", 0, None, "i"), Instr("label", result="L1"),
            Instr("if>=", "i", 10, "L2")] + body + \
           [Instr("+", "i", 1, "i"), Instr("goto", result="L1"), Instr("label", result="L2"),
            Instr("return", "r")]
    m, f, info = make(code, ints="abcdir", **kw)
    opt.licm(f, info, stats())
    return text(f.code)


def test_licm_hoists_invariant_and_chains():
    out = hoist_loop([Instr("*", "a", "b", "c"), Instr("+", "c", 1, "d"),
                      Instr("+", "r", "d", "r")])
    assert out.index("c = a * b") < out.index("d = c + 1") < out.index("L1:")
    assert out.index("r = r + d") > out.index("L1:")


def test_licm_leaves_unsafe_cases():
    out = hoist_loop([Instr("/", "a", "b", "c"), Instr("+", "r", "c", "r")])
    assert out.index("c = a / b") > out.index("L1:")          # divisor not a constant
    out = hoist_loop([Instr("*", "a", 2, "r")])
    assert out.index("r = a * 2") > out.index("L1:")          # r is live after the loop
    out = hoist_loop([Instr("copy", 7, None, "c"), Instr("copy", 8, None, "c"),
                      Instr("+", "r", "c", "r")])
    assert out.index("c = 7") > out.index("L1:")              # two definitions


def test_licm_load_rules():
    body = [Instr("load", "v", 4, "c"), Instr("+", "r", "c", "r")]
    out = hoist_loop(body, arrays=[("v", "int", (4,))])
    assert out.index("c = v[4]") < out.index("L1:")
    out = hoist_loop(body + [Instr("store", 1, 0, "v")], arrays=[("v", "int", (4,))])
    assert out.index("c = v[4]") > out.index("L1:")           # loop writes memory
    out = hoist_loop([Instr("load", "v", 40, "c"), Instr("+", "r", "c", "r")],
                     arrays=[("v", "int", (4,))])
    assert out.index("c = v[40]") > out.index("L1:")          # out of range: could fault


# ---------------------------------------------------------------------------
# whole programs
# ---------------------------------------------------------------------------
def programs():
    for c in sorted(glob.glob(str(VALID / "*.c"))):
        base = c[:-2]
        args = open(base + ".args").read().split() if os.path.exists(base + ".args") else []
        stdin = open(base + ".in", "rb").read() if os.path.exists(base + ".in") else b""
        yield c, args, stdin, open(base + ".expected", "rb").read()


def check_all(level):
    for c, args, stdin, expected in programs():
        module = build(open(c).read())
        opt.optimize(module, level)
        out, _ = run_ir(format_module(module), args, stdin)
        assert out == expected, f"{os.path.basename(c)} at -O{level}"


def test_every_valid_program_at_O1():
    check_all(1)


def test_every_valid_program_at_O2():
    check_all(2)


def test_static_counts_drop_with_level():
    sizes = []
    for level in (0, 1, 2):
        n = 0
        for c, *_ in programs():
            st = {}
            opt.optimize(build(open(c).read()), level, st)
            n += sum(st["instr_after"].values())
        sizes.append(n)
    # -O2 inlining trades static size for speed (documented in docs/PROJECT_DESCRIPTION.md), so allow it to be a little larger than -O1
    assert sizes[0] > sizes[1] and sizes[2] <= sizes[1] * 1.05, sizes


def test_input_instructions_are_not_mutated():
    module = build("int main(void){int a=2,b=a*4;printf(\"%d\",b);return 0;}")
    before = [(i.op, i.arg1, i.arg2, i.result) for i in module.functions[0].code]
    originals = list(module.functions[0].code)
    opt.optimize(module, 2)
    assert [(i.op, i.arg1, i.arg2, i.result) for i in originals] == before


def test_nopass_switch():
    code = [Instr("+", "a", 1, "b"), Instr("return", 0)]
    os.environ["NOPASS"] = "dce"
    try:
        assert "b = a + 1" in run_opt(list(code))
    finally:
        del os.environ["NOPASS"]
    assert run_opt([Instr(i.op, i.arg1, i.arg2, i.result) for i in code]) == ["return 0"]


def test_driver_flags():
    src = str(VALID / "opt_constants.c")
    main = [sys.executable, str(SRC / "main.py"), src]
    plain = subprocess.run(main + ["--tac"], capture_output=True, text=True).stdout
    fast = subprocess.run(main + ["--opt-tac", "-O2"], capture_output=True, text=True).stdout
    off = subprocess.run(main + ["--opt-tac", "-O0"], capture_output=True, text=True).stdout
    assert plain == off and len(fast) < len(plain)
    table = subprocess.run(main + ["--stats", "-O1"], capture_output=True, text=True).stdout
    assert "static instructions per function" in table and "TOTAL" in table
