"""Graph-colouring register allocator (decision P15).

colour(func, info, code, names, intrinsics) -> (regs, slots, nslots)
  regs   vreg -> physical register (Chaitin/Briggs optimistic colouring)
  slots  spilled vreg -> stack slot number; vregs that never live at the same
         time share a slot (same interference graph, cross-class edges kept)

Rules: a vreg live across a call to a user function may only use a callee-saved
register ($s0-$s7 / $f20-$f28); runtime routines and inline syscalls clobber no
allocatable register (P9), so they are not calls here. Spill cost is
(uses + defs) * 10^loop depth divided by degree.
"""
from phase4_optimization_codegen.ir_utils import (build_blocks, defs_uses, dominators,
                                                  find_loops, liveness, loop_depths)

INT_T = [f"$t{i}" for i in range(8)]
INT_S = [f"$s{i}" for i in range(8)]
FLT_T = ["$f4", "$f6", "$f8", "$f10"]
FLT_S = ["$f20", "$f22", "$f24", "$f26", "$f28"]
CALLEE_SAVED = set(INT_S) | set(FLT_S)


def build_graph(code, info, names, intrinsics):
    """Interference graph. Returns (adj, cost, crosses_call, copy_partner)."""
    blocks = build_blocks(code)
    live_in, live_out = liveness(blocks, code, info)
    depth = loop_depths(blocks, find_loops(blocks, dominators(blocks)))
    adj = {n: set() for n in names}
    cost = {n: 0.0 for n in names}
    crosses, partner = set(), {}

    def edge(a, b):
        if a != b and a in adj and b in adj:
            adj[a].add(b)
            adj[b].add(a)

    for blk in blocks:
        live = set(live_out[blk.idx])
        weight = 10 ** min(depth[blk.idx], 6)
        for k in range(blk.end - 1, blk.start - 1, -1):
            ins = code[k]
            defs, uses = defs_uses(ins, info)
            if ins.op == "call" and ins.arg1 not in intrinsics:
                crosses |= live - set(defs)
            skip = uses[0] if ins.op == "copy" and uses else None
            for d in defs:
                for l in live:
                    if l != skip:
                        edge(d, l)
                if skip is not None:
                    partner.setdefault(d, set()).add(skip)
                    partner.setdefault(skip, set()).add(d)
            for n in defs + uses:
                if n in cost:
                    cost[n] += weight
            live = (live - set(defs)) | set(uses)
    entry = sorted(live_in[0])
    for i, a in enumerate(entry):                    # live at entry: pairwise distinct
        for b in entry[i + 1:]:
            edge(a, b)
    return adj, cost, crosses, partner


def colour(func, info, code, names, intrinsics):
    """Chaitin/Briggs colouring: simplify (optimistic), select registers with copy-partner bias, then share stack slots among spilled vregs."""
    adj, cost, crosses, partner = build_graph(code, info, names, intrinsics)

    def allowed(n):
        flt = info.cls(n) == "f"
        if n in crosses:
            return FLT_S if flt else INT_S
        return FLT_T + FLT_S if flt else INT_T + INT_S

    def same(n):
        return [m for m in adj[n] if info.cls(m) == info.cls(n)]

    degree = {n: len(same(n)) for n in names}
    left, stack = set(names), []
    while left:
        easy = [n for n in left if degree[n] < len(allowed(n))]
        n = min(easy, key=str) if easy else min(left, key=lambda v: (cost[v] / max(degree[v], 1), v))
        left.discard(n)
        stack.append(n)
        for m in same(n):
            if m in left:
                degree[m] -= 1
    regs, spilled = {}, []
    while stack:
        n = stack.pop()
        taken = {regs[m] for m in adj[n] if m in regs}
        free = [r for r in allowed(n) if r not in taken]
        want = [regs[p] for p in partner.get(n, ()) if p in regs and regs[p] in free]
        if free:
            regs[n] = (want or free)[0]
        else:
            spilled.append(n)
    slots = {}
    for n in sorted(spilled, key=lambda v: (-cost[v], v)):
        taken = {slots[m] for m in adj[n] if m in slots}
        slots[n] = next(s for s in range(len(spilled)) if s not in taken)
    return regs, slots, (max(slots.values()) + 1 if slots else 0)
