"""Graph-colouring register allocator.

Hand-built IR programs (no parser needed) are run three ways and must agree:
the TAC interpreter, the -O0 assembly and the -O1 assembly (both on the tools/mini_mips.py
emulator, which poisons caller-saved registers on every return). A static verifier
also re-derives liveness and checks the colouring itself. The valid C programs get
the same treatment when the front end (PLY) is available; SPIM runs are in tools/run_spim.py.
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
for sub in ("src", "tools"):
    sys.path.insert(0, str(ROOT / sub))

from phase3_intermediate_code.tac import Instr as I, IRFunction, IRModule, IRVar, format_module  # noqa: E402
from phase3_intermediate_code.tac_interpreter import run_ir  # noqa: E402
from phase4_optimization_codegen.frame import INTRINSICS, allocate  # noqa: E402
from phase4_optimization_codegen.ir_utils import FuncInfo, build_blocks, defs_uses, liveness, lower_calls  # noqa: E402
from phase4_optimization_codegen.mips_generator import generate_mips  # noqa: E402
from phase4_optimization_codegen.register_allocator import CALLEE_SAVED  # noqa: E402
import mini_mips  # noqa: E402


def fn(name, params, ret, code, ints="", floats=""):
    f = IRFunction(name, [IRVar(n, t) for n, t in params], ret)
    f.temps = {**{n: "int" for n in ints.split()}, **{n: "float" for n in floats.split()}}
    f.code = code
    return f


def fib():
    return fn("fib", [("n", "int")], "int", [
        I("if<", "n", 2, "L1"), I("-", "n", 1, "t1"), I("param", "t1"), I("call", "fib", 1, "t2"),
        I("-", "n", 2, "t3"), I("param", "t3"), I("call", "fib", 1, "t4"), I("+", "t2", "t4", "t5"),
        I("return", "t5"), I("label", result="L1"), I("return", "n")], ints="t1 t2 t3 t4 t5")


def mixed():
    """7 arguments (3 on the stack), floats among them; result float."""
    code = [I("i2f", "a", None, "x"), I("+f", "x", "b", "y"), I("+", "a", "c", "s"), I("+", "s", "d", "s"),
            I("+", "s", "e", "s"), I("+", "s", "f", "s"), I("i2f", "s", None, "z"),
            I("+f", "y", "z", "y"), I("+f", "y", "g", "y"), I("return", "y")]
    return fn("mixed", [("a", "int"), ("b", "float"), ("c", "int"), ("d", "int"), ("e", "int"),
                        ("f", "int"), ("g", "float")], "float", code, ints="s", floats="x y z")


def main_pressure():
    """20 ints and 3 floats live across calls (forces spills), a loop and a float print."""
    n = 20
    names = [f"v{i}" for i in range(n)]
    code = [I("copy", i * 3 + 1, None, v) for i, v in enumerate(names)]
    code += [I("copy", 1.5, None, "fa"), I("copy", 2.25, None, "fb"), I("copy", 0.5, None, "fc"),
             I("param", 10), I("call", "fib", 1, "r"), I("print_int" and "param", "r"), I("call", "print_int", 1, None),
             I("param", 3), I("param", 1.0), I("param", 4), I("param", 5), I("param", 6), I("param", 7), I("param", 0.25),
             I("call", "mixed", 7, "m"), I("*f", "fa", "fb", "fm"), I("+f", "fm", "fc", "fm"), I("+f", "fm", "m", "fm"),
             I("param", "fm"), I("call", "print_float", 1, None),
             I("copy", 0, None, "i"), I("copy", 0, None, "acc"), I("label", result="LH"), I("if>=", "i", 7, "LX"),
             I("*", "i", "i", "sq"), I("+", "acc", "sq", "acc"), I("param", "i"), I("call", "fib", 1, "q"),
             I("+", "acc", "q", "acc"), I("+", "i", 1, "i"), I("goto", result="LH"), I("label", result="LX")]
    total = "acc"
    for k, v in enumerate(names):
        code.append(I("+", total, v, f"s{k}"))
        total = f"s{k}"
    code += [I("param", total), I("call", "print_int", 1, None), I("param", "fa"), I("call", "print_float", 1, None),
             I("return", 0)]
    temps = names + [f"s{k}" for k in range(n)] + "r m i acc sq q".split()
    f = fn("main", [], "int", code, ints=" ".join(temps), floats="fa fb fc fm")
    f.temps["m"] = "float"
    return f


def program():
    return IRModule(functions=[fib(), mixed(), main_pressure()])


def asm(level):
    return generate_mips(program(), level)


def test_O0_and_O1_agree_with_the_interpreter():
    want, _ = run_ir(format_module(program()))
    for level in (0, 1, 2):
        got, code = mini_mips.run(asm(level))
        assert got == want, (level, got, want)


def test_spills_happen_and_callee_saved_are_recorded():
    m = program()
    f = m.functions[2]
    info = FuncInfo(m, f)
    a = allocate(f, info, lower_calls(f.code), 1)
    mem = [loc[1] for loc in a.loc.values() if loc[0] == "m"]
    assert mem, "20 values across a call must spill"
    assert {r for kind, r in a.loc.values() if kind == "r"} & CALLEE_SAVED
    assert set(a.saved_off) <= CALLEE_SAVED


def verify(module):
    """Re-derive liveness; no two interfering vregs share a register, nothing live across a
    user call sits in a caller-saved register, entry-live values are distinct."""
    for f in module.functions:
        info, code = FuncInfo(module, f), lower_calls(f.code)
        loc = allocate(f, info, code, 1).loc
        blocks = build_blocks(code)
        live_in, live_out = liveness(blocks, code, info)
        for blk in blocks:
            live = set(live_out[blk.idx])
            for k in range(blk.end - 1, blk.start - 1, -1):
                ins = code[k]
                defs, uses = defs_uses(ins, info)
                if ins.op == "call" and ins.arg1 not in INTRINSICS:
                    for x in live - set(defs):
                        assert loc[x][0] == "m" or loc[x][1] in CALLEE_SAVED, (f.name, x)
                for d in defs:
                    for x in live:
                        same = x != d and loc[x] == loc[d] and not (ins.op == "copy" and uses == [x])
                        assert not same, (f.name, d, x, loc[d])
                live = (live - set(defs)) | set(uses)
        entry = sorted(live_in[0])
        assert len({loc[x] for x in entry}) == len(entry), (f.name, entry)


def test_static_verifier_on_handbuilt_program():
    verify(program())


def test_valid_programs_when_front_end_is_present():
    try:
        import ply  # noqa: F401
        from test_optimizer import build, programs
    except ImportError:
        print("    (ply missing: skipped)")
        return
    from phase4_optimization_codegen import optimizer as opt
    for c, args, stdin, expected in programs():
        for level in (1, 2):
            m = build(open(c).read())
            opt.optimize(m, level)
            verify(m)
            if not any(w in open(c).read() for w in ("scanf", "%c", "getchar")):
                out, _ = mini_mips.run(generate_mips(m, level), args, stdin)
                assert out == expected, (c, level)
