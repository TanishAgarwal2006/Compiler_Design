"""
TAC optimiser.

    optimize(module, level, stats=None)     changes the IRModule in place

Levels
    0   nothing
    1   constant folding, algebraic simplification, copy/constant propagation,
        dead code removal, control-flow clean-up
    2   level 1 plus common sub-expression elimination (loads too) and
        loop-invariant code motion

Every function is copied first (new Instr objects), then the passes run in
rounds until nothing changes (at most MAX_ROUNDS):

    simplify_cfg -> local_opt -> global_const_prop -> dce -> licm (level 2)

Debug aid: NOPASS=dce,licm switches the named passes off.

Only scalar vregs are ever renamed or removed. Global scalars, arrays and
string labels are plain addresses/memory, so no pass assumes anything about
their contents.
"""
import os

from collections import Counter

from phase3_intermediate_code.tac import (BINARY_OPS, UNARY_OPS, UNARY_TEXT,
                                          Instr, is_cond_jump)
from phase3_intermediate_code.tac_interpreter import (FLOAT_ARITH_FN, FLOAT_CMP_FN,
                                                      INT_FN, UNARY, RunError)
from phase4_optimization_codegen.inliner import inline_calls, tail_calls
from phase4_optimization_codegen.ir_utils import (FuncInfo, build_blocks, defs_uses,
                                                  dominators, find_loops, liveness,
                                                  reachable)

MAX_ROUNDS = 12
COUNTERS = ("folded", "copies_propagated", "cse", "dead_removed",
            "jumps_removed", "hoisted", "strength_reduced", "inlined", "tail_calls")
COMMUTATIVE = {"+", "*", "&", "|", "^", "==", "!=", "+f", "*f", "==f", "!=f"}
INVERSE = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}


# ---------------------------------------------------------------------------
# small helpers
# ---------------------------------------------------------------------------
def is_int(x) -> bool:
    return type(x) is int


def is_float(x) -> bool:
    return type(x) is float


def is_const(x) -> bool:
    return is_int(x) or is_float(x)


def key_of(x):
    """Hashable form of an operand (1 and 1.0, 0.0 and -0.0 stay different)."""
    return ("f", repr(x)) if is_float(x) else x


def snapshot(code) -> tuple:
    return tuple((i.op, key_of(i.arg1), key_of(i.arg2), key_of(i.result)) for i in code)


def count_instrs(code) -> int:
    """Static instruction count (labels are not instructions)."""
    return sum(1 for i in code if i.op != "label")


def use_slots(ins):
    """(field name, is_base) for every operand the instruction reads.

    A base field (load.arg1, store.result) must stay a name, so only another
    vreg may replace it, never a constant."""
    op = ins.op
    if op in ("copy", "param", "return") or op in UNARY_OPS:
        return [("arg1", False)]
    if op in BINARY_OPS or is_cond_jump(op):
        return [("arg1", False), ("arg2", False)]
    if op == "load":
        return [("arg1", True), ("arg2", False)]
    if op == "store":
        return [("arg1", False), ("arg2", False), ("result", True)]
    return []


def substitute(ins, env, stats) -> None:
    """Replace operands of ins by their value in env (vreg or constant)."""
    for attr, is_base in use_slots(ins):
        x = getattr(ins, attr)
        if isinstance(x, str) and x in env:
            value = env[x]
            if is_base and not isinstance(value, str):
                continue
            setattr(ins, attr, value)
            stats["copies_propagated"] += 1


# ---------------------------------------------------------------------------
# constant folding and algebraic simplification
# ---------------------------------------------------------------------------
def fold(ins):
    """copy-of-constant for an instruction whose operands are all constants,
    or None. Uses the interpreter's own tables so the semantics match."""
    op, a, b = ins.op, ins.arg1, ins.arg2
    if op in ("p2i", "i2p"):
        return None                              # the result must stay a pointer / an int, never a constant of the other class
    try:
        if op in INT_FN and is_int(a) and is_int(b):
            value = INT_FN[op](a, b)
        elif op in FLOAT_ARITH_FN and is_float(a) and is_float(b):
            value = FLOAT_ARITH_FN[op](a, b)
        elif op in FLOAT_CMP_FN and is_float(a) and is_float(b):
            value = FLOAT_CMP_FN[op](a, b)
        elif op in UNARY_OPS:
            fn, in_cls, _ = UNARY[UNARY_TEXT[op]]
            if (in_cls == "i" and not is_int(a)) or (in_cls == "f" and not is_float(a)):
                return None
            if op == "f2i" and (a != a or abs(a) >= 2 ** 31):
                return None                      # out of range: leave to the machine
            value = fn(a)
        else:
            return None
    except RunError:                             # division by zero stays in the program
        return None
    if is_float(value) and value != value:       # NaN cannot be written to the IR
        return None
    return Instr("copy", value, None, ins.result)


def power_of_two(x):
    """k when x == 2**k with 1 <= k <= 30, else None."""
    if is_int(x) and x > 1 and x & (x - 1) == 0 and x <= 2 ** 30:
        return x.bit_length() - 1
    return None


def simplify(ins, stats):
    """Algebraic identities for integer binary operators; returns a new Instr
    (or the same one when nothing applies)."""
    op, a, b, d = ins.op, ins.arg1, ins.arg2, ins.result
    if op not in INT_FN:
        return ins

    def cp(x):
        return Instr("copy", x, None, d)

    zero_a, zero_b = is_int(a) and a == 0, is_int(b) and b == 0
    one_a, one_b = is_int(a) and a == 1, is_int(b) and b == 1
    same = isinstance(a, str) and a == b

    if op in ("<<", ">>"):
        if is_int(b) and not 0 <= b <= 31:
            return Instr(op, a, b & 31, d)       # the machine only uses 5 bits
        if zero_b:
            return cp(a)
        if zero_a:
            return cp(0)
    elif op == "+":
        if zero_b:
            return cp(a)
        if zero_a:
            return cp(b)
    elif op == "-":
        if zero_b:
            return cp(a)
        if same:
            return cp(0)
    elif op == "*":
        if zero_a or zero_b:
            return cp(0)
        if one_b:
            return cp(a)
        if one_a:
            return cp(b)
        if is_int(b) and b == -1:
            return Instr("neg", a, None, d)
        if is_int(a) and a == -1:
            return Instr("neg", b, None, d)
        for x, y in ((a, b), (b, a)):            # x is the variable, y the constant
            k = power_of_two(y)
            if k is not None and isinstance(x, str):
                stats["strength_reduced"] += 1
                return Instr("<<", x, k, d)
    elif op == "/":
        if one_b:
            return cp(a)
    elif op == "%":
        if is_int(b) and b in (1, -1):
            return cp(0)
    elif op == "&":
        if zero_a or zero_b:
            return cp(0)
        if is_int(b) and b == -1:
            return cp(a)
        if is_int(a) and a == -1:
            return cp(b)
    elif op == "|" or op == "^":
        if zero_b:
            return cp(a)
        if zero_a:
            return cp(b)
        if op == "^" and same:
            return cp(0)
    elif same:                                   # comparisons of a value with itself
        return cp(1 if op in ("==", "<=", ">=") else 0)
    if op in COMMUTATIVE and is_int(a) and isinstance(b, str):
        return Instr(op, b, a, d)                # constant to the right
    return ins


def decide_jump(ins):
    """True / False when both operands of a conditional jump are constants."""
    rel, a, b = ins.op[2:], ins.arg1, ins.arg2
    if rel in FLOAT_CMP_FN and is_float(a) and is_float(b):
        return bool(FLOAT_CMP_FN[rel](a, b))
    if rel in INT_FN and is_int(a) and is_int(b):
        return bool(INT_FN[rel](a, b))
    return None


# ---------------------------------------------------------------------------
# local_opt
# ---------------------------------------------------------------------------
def cse_key(ins, info):
    """Key of a pure expression for the CSE table, or None if not eligible."""
    op = ins.op
    if op in BINARY_OPS:
        parts = [ins.arg1, ins.arg2]
        if op in COMMUTATIVE:
            parts.sort(key=lambda x: repr(key_of(x)))
    elif op in UNARY_OPS:
        parts = [ins.arg1]
    elif op == "load":
        parts = [ins.arg1, ins.arg2]
    else:
        return None
    if not info.is_vreg(ins.result) or any(info.is_global_scalar(p) for p in parts):
        return None
    return (op,) + tuple(key_of(p) for p in parts)


def kill(env, table, x) -> None:
    """Forget everything known about vreg x (it was just redefined)."""
    env.pop(x, None)
    for k in [k for k, v in env.items() if v == x]:
        del env[k]
    for k in [k for k, holder in table.items() if holder == x or x in k]:
        del table[k]


def local_opt(func, info, level, stats) -> None:
    """One forward scan with an environment that is reset at every label:
    copy/constant propagation, folding, simplification, constant jumps and
    (level 2) common sub-expression elimination.

    env maps a vreg to the vreg or constant it currently equals; table maps a
    pure expression to the vreg that holds its value."""
    env, table, out = {}, {}, []
    for ins in func.code:
        if ins.op == "label":
            env.clear()
            table.clear()
            out.append(ins)
            continue
        substitute(ins, env, stats)
        folded = fold(ins)
        if folded is not None:
            ins = folded
            stats["folded"] += 1
        else:
            ins = simplify(ins, stats)
        if is_cond_jump(ins.op):
            verdict = decide_jump(ins)
            if verdict is None:
                out.append(ins)
            elif verdict:
                out.append(Instr("goto", None, None, ins.result))
                stats["folded"] += 1
            else:
                stats["folded"] += 1
            continue
        key = cse_key(ins, info) if level >= 2 else None
        if key is not None and key in table:
            ins = Instr("copy", table[key], None, ins.result)
            stats["cse"] += 1
            key = None
        if ins.op == "copy" and ins.result == ins.arg1:
            continue                              # x = x, nothing to do
        if ins.op in ("store", "call"):
            for k in [k for k in table if k[0] == "load"]:
                del table[k]
        defs = defs_uses(ins, info)[0]
        for d in defs:
            kill(env, table, d)
        if ins.op == "copy" and defs and info.is_scalar(defs[0]) \
                and (is_const(ins.arg1) or info.is_scalar(ins.arg1)):
            env[ins.result] = ins.arg1
        if key is not None and defs[0] not in key:
            table[key] = defs[0]
        out.append(ins)
    func.code = out


# ---------------------------------------------------------------------------
# global_const_prop
# ---------------------------------------------------------------------------
def global_const_prop(func, info, stats) -> None:
    """A scalar vreg with exactly one definition, `copy constant`, whose
    block dominates every use gets the constant at every use."""
    code = func.code
    count, site = Counter(), {}
    for k, ins in enumerate(code):
        for d in defs_uses(ins, info)[0]:
            count[d] += 1
            site[d] = k
    consts = {}
    for d, k in site.items():
        ins = code[k]
        if count[d] == 1 and info.is_scalar(d) and d not in info.params \
                and ins.op == "copy" and is_const(ins.arg1):
            consts[d] = ins.arg1
    if not consts:
        return
    blocks = build_blocks(code)
    dom = dominators(blocks)
    block_of = {}
    for blk in blocks:
        for k in range(blk.start, blk.end):
            block_of[k] = blk.idx
    for k, ins in enumerate(code):
        for attr, _ in use_slots(ins):
            x = getattr(ins, attr)
            if x in consts:
                kd, db, ub = site[x], block_of[site[x]], block_of[k]
                if (db == ub and kd > k) or (db != ub and db not in dom[ub]):
                    del consts[x]
    for ins in code:
        substitute(ins, consts, stats)


# ---------------------------------------------------------------------------
# dce
# ---------------------------------------------------------------------------
REMOVABLE = {"copy", "load"} | BINARY_OPS | UNARY_OPS


def dce(func, info, stats) -> None:
    """Remove pure instructions whose vreg result is never read. A call whose
    result is dead stays but loses its destination. Repeats until stable."""
    while True:
        code = func.code
        blocks = build_blocks(code)
        _, live_out = liveness(blocks, code, info)
        dead = set()
        for blk in blocks:
            live = set(live_out[blk.idx])
            for k in range(blk.end - 1, blk.start - 1, -1):
                ins = code[k]
                defs, uses = defs_uses(ins, info)
                if defs and defs[0] not in live:
                    if ins.op in REMOVABLE:
                        dead.add(k)
                        continue
                    if ins.op == "call":
                        ins.result = None
                        defs = []
                live = (live - set(defs)) | set(uses)
        if not dead:
            return
        stats["dead_removed"] += len(dead)
        func.code = [ins for k, ins in enumerate(code) if k not in dead]


# ---------------------------------------------------------------------------
# simplify_cfg
# ---------------------------------------------------------------------------
def drop_unreachable(code) -> list:
    blocks = build_blocks(code)
    reach = reachable(blocks)
    return [ins for blk in blocks if blk.idx in reach for ins in code[blk.start:blk.end]]


def thread_jumps(code) -> None:
    """Jumps to a label that only holds `goto M` go straight to M."""
    nxt = {}
    for k, ins in enumerate(code):
        if ins.op == "label":
            j = k
            while j < len(code) and code[j].op == "label":
                j += 1
            if j < len(code) and code[j].op == "goto":
                nxt[ins.result] = code[j].result

    def final(label):
        seen, cur = {label}, label
        while cur in nxt:
            cur = nxt[cur]
            if cur in seen:
                return label                      # a jump cycle: leave it alone
            seen.add(cur)
        return cur

    for ins in code:
        if ins.op == "goto" or is_cond_jump(ins.op):
            ins.result = final(ins.result)


def labels_after(code, k) -> set:
    """Labels directly after position k (several labels may be stacked)."""
    found = set()
    k += 1
    while k < len(code) and code[k].op == "label":
        found.add(code[k].result)
        k += 1
    return found


def drop_redundant_jumps(code, stats) -> list:
    """Delete a jump to the next label; turn `if c goto L1; goto L2; L1:`
    into `if !c goto L2` (integer comparisons only: NaN breaks the inverse)."""
    out, k = [], 0
    while k < len(code):
        ins = code[k]
        jump = ins.op == "goto" or is_cond_jump(ins.op)
        if jump and ins.result in labels_after(code, k):
            stats["jumps_removed"] += 1
        elif is_cond_jump(ins.op) and ins.op[2:] in INVERSE and k + 1 < len(code) \
                and code[k + 1].op == "goto" and ins.result in labels_after(code, k + 1):
            out.append(Instr("if" + INVERSE[ins.op[2:]], ins.arg1, ins.arg2, code[k + 1].result))
            stats["jumps_removed"] += 1
            k += 1
        else:
            out.append(ins)
        k += 1
    return out


def drop_unused_labels(code) -> list:
    used = {i.result for i in code if i.op == "goto" or is_cond_jump(i.op)}
    return [i for i in code if i.op != "label" or i.result in used]


def simplify_cfg(func, stats) -> None:
    """Unreachable code, jump threading, redundant jumps and unused labels,
    repeated until the code stops changing."""
    while True:
        before = snapshot(func.code)
        code = drop_unreachable(func.code)
        thread_jumps(code)
        code = drop_redundant_jumps(code, stats)
        func.code = drop_unused_labels(code)
        if snapshot(func.code) == before:
            return


# ---------------------------------------------------------------------------
# licm
# ---------------------------------------------------------------------------
def safe_constant_load(ins, info) -> bool:
    """A load that cannot fault when run early: constant in-range offset into
    a named local or global array."""
    base, off = ins.arg1, ins.arg2
    if not is_int(off) or off < 0 or info.is_vreg(base):
        return False
    if info.is_local_array(base):
        dims, elem = info.array_dims[base], info.array_type[base]
    elif base in info.globals and info.globals[base][1]:
        elem, dims = info.globals[base]
    else:
        return False
    width = 1 if elem == "char" else 4
    size = width
    for d in dims:
        size *= d
    return off + width <= size


def licm(func, info, stats) -> bool:
    """Hoist loop-invariant instructions into the loop's single entry block.
    Handles one loop per call (the caller repeats); returns True if it moved
    something.

    An instruction moves when it is a copy/unary/binary (or a safe constant
    load when the loop has no store or call), its vreg result is defined once
    in the loop, is not live into the header and not live out of any loop
    exit, and every operand is a constant, an address, or a vreg that the loop
    does not change (or one that was hoisted already)."""
    code = func.code
    blocks = build_blocks(code)
    loops = find_loops(blocks, dominators(blocks))
    if not loops:
        return False
    live_in, _ = liveness(blocks, code, info)
    for loop in sorted(loops, key=lambda lp: len(lp.body)):
        outside = [p for p in blocks[loop.header].pred if p not in loop.body]
        if len(outside) != 1:
            continue
        pre = blocks[outside[0]]
        last = code[pre.end - 1]
        if last.op == "return" or is_cond_jump(last.op):
            continue
        order = sorted(k for b in loop.body for k in range(blocks[b].start, blocks[b].end))
        defcount = Counter(d for k in order for d in defs_uses(code[k], info)[0])
        opaque = any(code[k].op in ("store", "call") for k in order)
        exit_live = set()
        for b in loop.body:
            for s in blocks[b].succ:
                if s not in loop.body:
                    exit_live |= live_in[s]
        moved = []
        grew = True
        while grew:
            grew = False
            moved_defs = {code[k].result for k in moved}
            for k in order:
                ins = code[k]
                if k in moved or not hoistable(ins, info, opaque, defcount, moved_defs,
                                               live_in[loop.header], exit_live):
                    continue
                moved.append(k)
                grew = True
                moved_defs.add(ins.result)
        if not moved:
            continue
        moved.sort()
        chosen = [code[k] for k in moved]
        gone = set(moved)
        rest = [ins for k, ins in enumerate(code) if k not in gone]
        # position of the end of the pre-header block in the shortened list
        cut = pre.end - sum(1 for k in moved if k < pre.end)
        if last.op == "goto":
            cut -= 1
        func.code = rest[:cut] + chosen + rest[cut:]
        stats["hoisted"] += len(chosen)
        return True
    return False


def hoistable(ins, info, opaque, defcount, moved_defs, header_live, exit_live) -> bool:
    """The per-instruction test of licm (see its docstring)."""
    if ins.op == "load":
        if opaque or not safe_constant_load(ins, info):
            return False
    elif ins.op not in ("copy",) and ins.op not in UNARY_OPS and ins.op not in BINARY_OPS:
        return False
    d = ins.result
    if not info.is_scalar(d) or defcount[d] != 1 or d in header_live or d in exit_live:
        return False
    if ins.op in ("/", "%") and not (is_int(ins.arg2) and ins.arg2 != 0):
        return False
    for x in (ins.arg1, ins.arg2):
        if isinstance(x, str):
            if info.is_global_scalar(x):
                return False
            if info.is_vreg(x) and defcount[x] and x not in moved_defs:
                return False
    return True


# ---------------------------------------------------------------------------
# driver
# ---------------------------------------------------------------------------
def prune_declarations(func) -> None:
    """Drop temps and locals that no instruction mentions any more."""
    used = set()
    for ins in func.code:
        for x in (ins.arg1, ins.arg2, ins.result):
            if isinstance(x, str):
                used.add(x)
    func.temps = {n: t for n, t in func.temps.items() if n in used}
    func.locals = [v for v in func.locals if v.name in used]


def optimize(module, level: int, stats=None) -> None:
    """Optimise every function of the module in place (see the module
    docstring). stats, if given, receives the counters plus instr_before and
    instr_after (static instruction counts per function)."""
    stats = stats if stats is not None else {}
    for name in COUNTERS:
        stats.setdefault(name, 0)
    before = stats.setdefault("instr_before", {})
    after = stats.setdefault("instr_after", {})
    off = set(os.environ.get("NOPASS", "").split(","))
    for func in module.functions:
        func.code = [Instr(i.op, i.arg1, i.arg2, i.result) for i in func.code]
        before[func.name] = count_instrs(func.code)
    if level >= 2 and "inline" not in off:                      # inlining and tail calls
        inline_calls(module, stats)
        tail_calls(module, stats)
    for func in module.functions:
        if level >= 1:
            info = FuncInfo(module, func)
            for _ in range(MAX_ROUNDS):
                start = snapshot(func.code)
                if "simplify_cfg" not in off:
                    simplify_cfg(func, stats)
                if "local_opt" not in off:
                    local_opt(func, info, level, stats)
                if "global_const_prop" not in off:
                    global_const_prop(func, info, stats)
                if "dce" not in off:
                    dce(func, info, stats)
                if level >= 2 and "licm" not in off:
                    licm(func, info, stats)
                if snapshot(func.code) == start:
                    break
            prune_declarations(func)
        after[func.name] = count_instrs(func.code)


def format_stats(stats, level) -> str:
    """Text table for --stats: optimiser counters and static instruction
    counts (before -> after) per function."""
    lines = [f"Optimiser statistics (-O{level})"]
    for name in COUNTERS:
        lines.append(f"  {name:<18}{stats.get(name, 0):>6}")
    lines.append("  static instructions per function (before -> after)")
    before, after = stats.get("instr_before", {}), stats.get("instr_after", {})
    for name in before:
        lines.append(f"    {name:<20}{before[name]:>6} -> {after.get(name, 0):>5}")
    lines.append(f"    {'TOTAL':<20}{sum(before.values()):>6} -> {sum(after.values()):>5}")
    return "\n".join(lines)
