"""Stack frame layout and variable locations of one function (decisions P7, P8).

Allocation.loc maps a vreg to ('r', '$s1') or ('m', frame offset). At -O0 every
referenced vreg gets its own 4-byte stack slot; at -O1/-O2 register_allocator.colour
assigns registers and shared spill slots.

Frame, low to high address: outgoing stack args | local arrays | spill slots |
saved callee-saved registers | saved $ra. The size is rounded up to 8.
"""
from dataclasses import dataclass, field

from phase3_intermediate_code.tac import TypeTable
from phase4_optimization_codegen.ir_utils import read_fields
from phase4_optimization_codegen.register_allocator import CALLEE_SAVED, colour

WIDTH = TypeTable({"int": 4, "char": 1, "float": 4, "str": 4}, 4)
INLINE = ("print_int", "print_char", "print_str", "exit")      # plain syscalls: not calls (P9)
INTRINSICS = INLINE + ("print_float", "read_int", "read_char", "read_float", "read_str", "atoi", "at_eof", "sqrt", "fabs", "sbrk")


@dataclass
class Allocation:
    loc: dict = field(default_factory=dict)          # vreg -> ('r', reg) | ('m', offset)
    arrays: dict = field(default_factory=dict)       # local array -> frame offset
    saved_off: dict = field(default_factory=dict)    # callee-saved reg -> frame offset
    frame_size: int = 0
    has_calls: bool = False                          # needs $ra saved
    ra_off: int = 0


def array_bytes(var) -> int:
    """Bytes of a local array, rounded up to a multiple of 4."""
    n = WIDTH[var.type]
    for d in var.dims:
        n *= d
    return (n + 3) // 4 * 4


def referenced(code, params) -> set:
    """Every name some instruction mentions, plus the parameter names."""
    names = {p.name for p in params}
    for ins in code:
        names.update(x for x in read_fields(ins) if isinstance(x, str))
        if isinstance(ins.result, str):
            names.add(ins.result)
    return names


def allocate(func, info, code, level) -> Allocation:
    """Frame layout for `func` (code = its lowered instructions); -O0 style."""
    a = Allocation()
    user_calls = [i for i in code if i.op == "call" and i.arg1 not in INTRINSICS]
    a.has_calls = any(i.op == "call" and i.arg1 not in INLINE for i in code)
    max_args = max((len(i.arg2) for i in user_calls), default=0)
    off = 4 * max(0, max_args - 4)
    used = referenced(code, func.params)
    for v in func.locals:
        if v.dims and v.name in used:
            a.arrays[v.name] = off
            off += array_bytes(v)
    names = [n for n in list(info.vtype) + sorted(info.array_params) if n in used]
    if level == 0:                                   # every vreg in its own slot
        for name in names:
            a.loc[name] = ("m", off)
            off += 4
    else:
        regs, slots, nslots = colour(func, info, code, names, INTRINSICS)
        for name in names:
            a.loc[name] = ("r", regs[name]) if name in regs else ("m", off + 4 * slots[name])
        off += 4 * nslots
        for reg in sorted(set(regs.values()) & CALLEE_SAVED):
            a.saved_off[reg] = off
            off += 4
    if a.has_calls:
        a.ra_off = off
        off += 4
    a.frame_size = (off + 7) // 8 * 8
    return a
