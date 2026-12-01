"""Inlining of small functions and self tail calls (-O2 only).

inline_calls  replaces `param ...; r = call g, n` by a renamed copy of g's body when g is small
              (<= 15 instructions), has no arrays, never calls itself and is not main.
              One round, based on snapshots of the original bodies, so it always terminates.
tail_calls    turns `param ...; t = call f, n; return t` inside f itself into parameter
              assignments plus `goto` to a label at the top of f.
Both only touch the IR text level; the interpreter is the oracle (see test_inline_tail.py).
"""
from phase3_intermediate_code.tac import Instr, is_cond_jump

MAX_INLINE = 15


def size(code) -> int:
    return sum(1 for i in code if i.op != "label")


def eligible(f) -> bool:
    """Small, array-free, not recursive, not main."""
    has_arrays = any(v.dims for v in list(f.params) + list(f.locals))
    self_call = any(i.op == "call" and i.arg1 == f.name for i in f.code)
    return f.name != "main" and size(f.code) <= MAX_INLINE and not has_arrays and not self_call


def expand(g, args, result, uid, caller):
    """Instructions that replace one call of g (g is a snapshot, never modified)."""
    ren = {v.name: f"{v.name}.i{uid}" for v in list(g.params) + list(g.locals)}
    ren.update({t: f"{t}.i{uid}" for t in g.temps})
    for v in list(g.params) + list(g.locals):
        caller.temps[ren[v.name]] = v.type
    for t, ty in g.temps.items():
        caller.temps[ren[t]] = ty
    end = f"E.i{uid}"
    m = lambda x: ren.get(x, x) if isinstance(x, str) else x           # noqa: E731
    out = [Instr("copy", a, None, ren[p.name]) for p, a in zip(g.params, args)]
    for i in g.code:
        if i.op == "label":
            out.append(Instr("label", None, None, f"{i.result}.i{uid}"))
        elif i.op == "goto" or is_cond_jump(i.op):
            out.append(Instr(i.op, m(i.arg1), m(i.arg2), f"{i.result}.i{uid}"))
        elif i.op == "return":
            if result is not None and i.arg1 is not None:
                out.append(Instr("copy", m(i.arg1), None, result))
            out.append(Instr("goto", None, None, end))
        elif i.op == "call":                                           # arg1 is a function name
            out.append(Instr("call", i.arg1, i.arg2, m(i.result)))
        else:
            out.append(Instr(i.op, m(i.arg1), m(i.arg2), m(i.result)))
    out.append(Instr("label", None, None, end))
    return out


def inline_calls(module, stats) -> None:
    """Inline every call to an eligible function (one round)."""
    snap = {f.name: f for f in module.functions if eligible(f)}
    snap = {n: type("S", (), {"name": n, "params": f.params, "locals": f.locals, "temps": dict(f.temps),
                              "code": [Instr(i.op, i.arg1, i.arg2, i.result) for i in f.code]})
            for n, f in snap.items()}
    uid = 0
    for f in module.functions:
        out = []
        for ins in f.code:
            g = snap.get(ins.arg1) if ins.op == "call" else None
            n = ins.arg2 if g else 0
            run = out[len(out) - n:] if n else []
            if g is None or len(run) != n or any(r.op != "param" for r in run) or len(g.params) != n:
                out.append(ins)
                continue
            del out[len(out) - n:]
            uid += 1
            out += expand(g, [r.arg1 for r in run], ins.result, uid, f)
            stats["inlined"] += 1
        f.code = out


def tail_calls(module, stats) -> None:
    """Self tail call -> parameter copies and a jump to the top of the function."""
    for f in module.functions:
        top, res, k, i = f"T.{f.name}", [], 0, 0
        n = len(f.params)
        while i < len(f.code):
            ins = f.code[i]
            nxt = f.code[i + 1] if i + 1 < len(f.code) else None
            run = res[len(res) - n:] if n else []
            if (ins.op == "call" and ins.arg1 == f.name and ins.arg2 == n >= 1 and nxt is not None
                    and nxt.op == "return" and nxt.arg1 == ins.result
                    and len(run) == n and all(r.op == "param" for r in run)
                    and all(not p.dims or r.arg1 == p.name for p, r in zip(f.params, run))):
                del res[len(res) - n:]
                moves = []
                for p, r in zip(f.params, run):
                    a = r.arg1
                    if p.dims or a == p.name:
                        continue
                    if isinstance(a, str):                         # read every argument before any write
                        f.temps[f"{p.name}.t{k}"] = p.type
                        res.append(Instr("copy", a, None, f"{p.name}.t{k}"))
                        a = f"{p.name}.t{k}"
                    moves.append(Instr("copy", a, None, p.name))
                res += moves + [Instr("goto", None, None, top)]
                stats["tail_calls"] += 1
                k += 1
                i += 2
            else:
                res.append(ins)
                i += 1
        if k:
            f.code = [Instr("label", None, None, top)] + res
