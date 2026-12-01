"""
Helpers shared by the Phase 4 optimiser and the MIPS back end.

  FuncInfo     what every name in one function is (scalar vreg, array, global)
  defs_uses    vregs written / read by one instruction
  build_blocks basic blocks with successor and predecessor lists
  liveness     live-in / live-out sets of vregs per block
  dominators   dominator sets, find_loops natural loops, loop_depths nesting
  lower_calls  fold each run of `param` instructions into its `call`

Terms used everywhere in Phase 4:
  vreg  a name that will live in a register: scalar locals, scalar params,
        temps, and array parameters (they hold a pointer). Local arrays and
        globals are memory, never vregs.
  class "i" for int/char/str/pointer vregs, "f" for float vregs.

Lowered calls: lower_calls() turns   param a / param b / r = call f, 2
into one Instr("call", "f", [a, b], r), so arg2 is the list of arguments
instead of a count. defs_uses understands both forms.
"""
from dataclasses import dataclass, field

from phase3_intermediate_code.tac import (BINARY_OPS as BINARY_SET, UNARY_OPS as UNARY_SET,
                                          Instr, is_cond_jump)

JUMPS = ("goto", "return")


class FuncInfo:
    """Name information for one function of a module."""

    def __init__(self, module, func):
        self.func = func
        self.vtype = {}          # scalar vreg name -> IR type
        self.array_type = {}     # local array / array parameter -> element type
        self.array_dims = {}
        self.params = {p.name for p in func.params}
        self.array_params = set()
        for v in list(func.params) + list(func.locals):
            if v.dims:
                self.array_type[v.name] = v.type
                self.array_dims[v.name] = v.dims
                if v.name in self.params:
                    self.array_params.add(v.name)
            else:
                self.vtype[v.name] = v.type
        for name, t in func.temps.items():
            self.vtype[name] = t
        self.globals = {g.name: (g.type, g.dims) for g in module.globals}
        self.strings = {label for label, _ in module.strings}

    def is_scalar(self, x) -> bool:
        return isinstance(x, str) and x in self.vtype

    def is_vreg(self, x) -> bool:
        return isinstance(x, str) and (x in self.vtype or x in self.array_params)

    def is_local_array(self, x) -> bool:
        return isinstance(x, str) and x in self.array_type and x not in self.array_params

    def is_global_scalar(self, x) -> bool:
        if not isinstance(x, str) or x in self.vtype or x in self.array_type:
            return False
        return x in self.globals and not self.globals[x][1]

    def cls(self, x) -> str:
        """Register class of a vreg: "f" for float, otherwise "i"."""
        return "f" if self.vtype.get(x) == "float" else "i"


# ---------------------------------------------------------------------------
# operands of one instruction
# ---------------------------------------------------------------------------
def read_fields(ins) -> list:
    """Operands the instruction reads, as raw values (constants included)."""
    op = ins.op
    if op in ("copy", "param", "return") or op in UNARY_SET:
        return [ins.arg1]
    if op in BINARY_SET or is_cond_jump(op) or op == "load":
        return [ins.arg1, ins.arg2]
    if op == "store":
        return [ins.arg1, ins.arg2, ins.result]
    if op == "call" and isinstance(ins.arg2, list):
        return list(ins.arg2)
    return []


def defs_uses(ins, info):
    """(defs, uses): the vregs written and read by one instruction."""
    uses = [x for x in read_fields(ins) if info.is_vreg(x)]
    defs = []
    writes = ins.op in ("copy", "load") or ins.op in UNARY_SET or ins.op in BINARY_SET
    if (writes or ins.op == "call") and info.is_vreg(ins.result):
        defs.append(ins.result)
    return defs, uses



# ---------------------------------------------------------------------------
# basic blocks
# ---------------------------------------------------------------------------
@dataclass
class Block:
    idx: int
    start: int                  # index of the first instruction in the code list
    end: int                    # one past the last
    succ: list = field(default_factory=list)
    pred: list = field(default_factory=list)


def build_blocks(code) -> list:
    """Split a code list into basic blocks and connect them."""
    n = len(code)
    leader = [False] * n
    for k, ins in enumerate(code):
        if k == 0:
            leader[k] = True
        if ins.op == "label" and (k == 0 or code[k - 1].op != "label"):
            leader[k] = True
        if (ins.op in JUMPS or is_cond_jump(ins.op)) and k + 1 < n:
            leader[k + 1] = True
    starts = [k for k in range(n) if leader[k]]
    blocks = [Block(b, s, starts[b + 1] if b + 1 < len(starts) else n)
              for b, s in enumerate(starts)]
    where = {}
    for blk in blocks:
        for k in range(blk.start, blk.end):
            if code[k].op == "label":
                where[code[k].result] = blk.idx
    for blk in blocks:
        last = code[blk.end - 1]
        if last.op == "goto":
            targets = [where[last.result]]
        elif last.op == "return":
            targets = []
        else:
            targets = []
            if is_cond_jump(last.op):
                targets.append(where[last.result])
            if blk.idx + 1 < len(blocks):
                targets.append(blk.idx + 1)
        for t in targets:
            if t not in blk.succ:
                blk.succ.append(t)
                blocks[t].pred.append(blk.idx)
    return blocks


# ---------------------------------------------------------------------------
# liveness
# ---------------------------------------------------------------------------
def liveness(blocks, code, info):
    """Return (live_in, live_out): one set of vregs per block."""
    use = [set() for _ in blocks]
    dfn = [set() for _ in blocks]
    for blk in blocks:
        for k in range(blk.start, blk.end):
            d, u = defs_uses(code[k], info)
            use[blk.idx].update(x for x in u if x not in dfn[blk.idx])
            dfn[blk.idx].update(d)
    live_in = [set() for _ in blocks]
    live_out = [set() for _ in blocks]
    changed = True
    while changed:
        changed = False
        for blk in reversed(blocks):
            out = set()
            for s in blk.succ:
                out |= live_in[s]
            new_in = use[blk.idx] | (out - dfn[blk.idx])
            if out != live_out[blk.idx] or new_in != live_in[blk.idx]:
                live_out[blk.idx], live_in[blk.idx] = out, new_in
                changed = True
    return live_in, live_out


# ---------------------------------------------------------------------------
# dominators and loops
# ---------------------------------------------------------------------------
def reachable(blocks) -> set:
    seen, work = {0}, [0]
    while work:
        for s in blocks[work.pop()].succ:
            if s not in seen:
                seen.add(s)
                work.append(s)
    return seen


def dominators(blocks) -> list:
    """dom[b] = set of blocks that dominate b (only reachable blocks matter)."""
    reach = reachable(blocks)
    dom = [set(reach) for _ in blocks]
    dom[0] = {0}
    changed = True
    while changed:
        changed = False
        for blk in blocks[1:]:
            if blk.idx not in reach:
                continue
            preds = [p for p in blk.pred if p in reach]
            new = set.intersection(*(dom[p] for p in preds)) | {blk.idx}
            if new != dom[blk.idx]:
                dom[blk.idx] = new
                changed = True
    return dom


@dataclass
class Loop:
    header: int
    body: set


def find_loops(blocks, dom) -> list:
    """Natural loops, one per header (loops sharing a header are merged)."""
    by_header = {}
    for blk in blocks:
        for h in blk.succ:
            if h in dom[blk.idx]:                     # back edge blk -> h
                body = by_header.setdefault(h, {h})
                work = [blk.idx]
                while work:
                    n = work.pop()
                    if n not in body:
                        body.add(n)
                        work.extend(blocks[n].pred)
    return [Loop(h, body) for h, body in by_header.items()]


def loop_depths(blocks, loops) -> list:
    """Loop nesting depth of every block (0 = not in a loop)."""
    return [sum(1 for lp in loops if b.idx in lp.body) for b in blocks]


# ---------------------------------------------------------------------------
# calls
# ---------------------------------------------------------------------------
def lower_calls(code) -> list:
    """New code list where each `param ... call` run is one call instruction.

    The Instr objects of the input are not changed."""
    out, pending = [], []
    for ins in code:
        if ins.op == "param":
            pending.append(ins.arg1)
        elif ins.op == "call":
            n = ins.arg2
            args = pending[len(pending) - n:]
            del pending[len(pending) - n:]
            out.append(Instr("call", ins.arg1, args, ins.result))
        else:
            out.append(ins)
    return out
