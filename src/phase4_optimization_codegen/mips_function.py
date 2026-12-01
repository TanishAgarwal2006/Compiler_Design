"""Instruction selection for one IR function.

FunctionGen turns the (lowered) TAC of one function into MIPS text. Operand
access goes through use / def_reg / commit so that the register allocator only has to put vregs
into registers: a vreg living in a register is used in place, one living in a
stack slot or a global is loaded into / stored from a scratch register.

Scratch registers (P6): ints $t8 value, $t9 offset, $v1 address;
floats $f0, $f2 operands, $f30 conversion temp.
"""
import struct

from phase3_intermediate_code.tac import FLOAT_BINARY, INT_BINARY, UNARY_OPS, ir_elem, is_cond_jump, to_f32
from phase3_intermediate_code.tac_interpreter import wrap32
from phase4_optimization_codegen.frame import INLINE, allocate
from phase4_optimization_codegen.ir_utils import FuncInfo, build_blocks, liveness, lower_calls

T8, T9, V1 = "$t8", "$t9", "$v1"
F0, F2, F30 = "$f0", "$f2", "$f30"
SYSCALL = {"print_int": 1, "print_char": 11, "print_str": 4, "exit": 17}
FLOAT_ARITH = {"+f": "add.s", "-f": "sub.s", "*f": "mul.s", "/f": "div.s"}
# float relation -> (compare instruction, swap operands, result is the negation)
FCMP = {"==": ("c.eq.s", 0, 0), "!=": ("c.eq.s", 0, 1), "<": ("c.lt.s", 0, 0),
        "<=": ("c.le.s", 0, 0), ">": ("c.lt.s", 1, 0), ">=": ("c.le.s", 1, 0)}
BRANCH = {"==": "beq", "!=": "bne", "<": "blt", "<=": "ble", ">": "bgt", ">=": "bge"}
BRANCH_ZERO = {"<": "bltz", "<=": "blez", ">": "bgtz", ">=": "bgez"}
REG_OP = {"+": "addu", "-": "subu", "*": "mul", "&": "and", "|": "or", "^": "xor"}


def fits16(c) -> bool:
    return -32768 <= c <= 32767


def f32bits(x) -> int:
    return struct.unpack("<I", struct.pack("<f", to_f32(float(x))))[0]


class FunctionGen:
    def __init__(self, module, func, level, counter):
        self.func = func
        self.info = FuncInfo(module, func)
        self.code = lower_calls(func.code)
        self.alloc = allocate(func, self.info, self.code, level)
        self.counter = counter                 # shared iterator for __cN labels
        self.ret_label = f"f_{func.name}_ret"
        self.ret_used = False
        self.out = []

    # ---- output ------------------------------------------------------------
    def emit(self, text):
        self.out.append("    " + text)

    def mv(self, dst, src, f=False):
        if dst != src:
            self.emit(f"{'mov.s' if f else 'move'} {dst}, {src}")

    # ---- operands ----------------------------------------------------------
    def is_f(self, x) -> bool:
        """True when operand x is float class."""
        if isinstance(x, float):
            return True
        if isinstance(x, str):
            if self.info.is_vreg(x):
                return self.info.cls(x) == "f"
            return self.info.is_global_scalar(x) and self.info.globals[x][0] == "float"
        return False

    def use(self, x, scratch):
        """Register holding int-class operand x (loaded into scratch if needed)."""
        if isinstance(x, int):
            x = wrap32(x)
            if x == 0:
                return "$zero"
            self.emit(f"li {scratch}, {x}")
            return scratch
        loc = self.alloc.loc.get(x)
        if loc and loc[0] == "r":
            return loc[1]
        if loc:
            self.emit(f"lw {scratch}, {loc[1]}($sp)")
        elif x in self.alloc.arrays:
            self.emit(f"addiu {scratch}, $sp, {self.alloc.arrays[x]}")
        elif x in self.info.globals:
            self.emit(f"{'la' if self.info.globals[x][1] else 'lw'} {scratch}, g_{x}")
        else:                                              # string label
            self.emit(f"la {scratch}, {x}")
        return scratch

    def use_f(self, x, scratch):
        """Register holding float-class operand x (loaded into scratch if needed)."""
        if isinstance(x, (int, float)):
            bits = f32bits(x)
            if bits == 0:
                self.emit(f"mtc1 $zero, {scratch}")
            else:
                self.emit(f"li {T8}, 0x{bits:08x}")
                self.emit(f"mtc1 {T8}, {scratch}")
            return scratch
        loc = self.alloc.loc.get(x)
        if loc and loc[0] == "r":
            return loc[1]
        if loc:
            self.emit(f"lwc1 {scratch}, {loc[1]}($sp)")
        else:
            self.emit(f"lwc1 {scratch}, g_{x}")
        return scratch

    def into(self, x, target):
        self.mv(target, self.use(x, target))

    def into_f(self, x, target):
        self.mv(target, self.use_f(x, target), True)

    def def_reg(self, d, scratch):
        """Register to compute d in: its own, or the scratch."""
        loc = self.alloc.loc.get(d)
        return loc[1] if loc and loc[0] == "r" else scratch

    def commit(self, d, reg):
        """Make d hold the value in reg (store to its slot/global if needed)."""
        f = self.is_f(d)
        loc = self.alloc.loc.get(d)
        if loc and loc[0] == "r":
            self.mv(loc[1], reg, f)
        else:
            where = f"{loc[1]}($sp)" if loc else f"g_{d}"
            self.emit(f"{'swc1' if f else 'sw'} {reg}, {where}")

    # ---- function frame ----------------------------------------------------
    def adjust_sp(self, delta):
        n = abs(delta)
        if n > 32000:
            self.emit(f"li {T8}, {n}")
            self.emit(f"{'subu' if delta < 0 else 'addu'} $sp, $sp, {T8}")
        elif n:
            self.emit(f"addiu $sp, $sp, {delta}")

    def prologue(self):
        a = self.alloc
        self.out.append(f"f_{self.func.name}:")
        self.adjust_sp(-a.frame_size)
        if a.has_calls:
            self.emit(f"sw $ra, {a.ra_off}($sp)")
        for reg, off in a.saved_off.items():
            self.emit(f"{'swc1' if reg.startswith('$f') else 'sw'} {reg}, {off}($sp)")
        blocks = build_blocks(self.code)
        live_in, _ = liveness(blocks, self.code, self.info)
        for k, p in enumerate(self.func.params):
            if p.name not in a.loc or p.name not in live_in[0]:   # dead on entry: no move
                continue
            f = not p.dims and p.type == "float"
            if k < 4:
                src = f"$f{12 + 2 * k}" if f else f"$a{k}"
            else:
                src = F0 if f else T8
                self.emit(f"{'lwc1' if f else 'lw'} {src}, {a.frame_size + (k - 4) * 4}($sp)")
            self.commit(p.name, src)
        params = {p.name for p in self.func.params}
        for name in sorted(live_in[0] - params):               # P14: zero uninitialised locals
            if name in a.loc:
                self.commit_zero(name)

    def commit_zero(self, name):
        loc = self.alloc.loc[name]
        if loc[0] == "m":
            self.emit(f"sw $zero, {loc[1]}($sp)")
        elif self.is_f(name):
            self.emit(f"mtc1 $zero, {loc[1]}")
        else:
            self.emit(f"move {loc[1]}, $zero")

    def epilogue(self):
        a = self.alloc
        if self.ret_used:
            self.out.append(f"{self.ret_label}:")
        for reg, off in a.saved_off.items():
            self.emit(f"{'lwc1' if reg.startswith('$f') else 'lw'} {reg}, {off}($sp)")
        if a.has_calls:
            self.emit(f"lw $ra, {a.ra_off}($sp)")
        self.adjust_sp(a.frame_size)
        self.emit("jr $ra")

    def generate(self) -> list:
        self.prologue()
        for k, ins in enumerate(self.code):
            self.gen_instr(ins, k == len(self.code) - 1)
        self.epilogue()
        return self.out

    # ---- instructions ------------------------------------------------------
    def gen_instr(self, ins, last):
        op = ins.op
        if op == "label":
            self.out.append(f"{ins.result}:")
        elif op == "goto":
            self.emit(f"j {ins.result}")
        elif op == "copy":
            self.gen_copy(ins)
        elif op in INT_BINARY or op == "+p":
            self.int_binary(ins)
        elif op in FLOAT_BINARY:
            self.float_binary(ins)
        elif op in UNARY_OPS:
            self.unary(ins)
        elif is_cond_jump(op):
            self.cond_jump(ins)
        elif op == "load":
            self.gen_load(ins)
        elif op == "store":
            self.gen_store(ins)
        elif op == "call":
            self.gen_call(ins)
        elif op == "return":
            self.gen_return(ins, last)
        else:
            raise ValueError(f"cannot generate code for {op!r}")

    def gen_copy(self, ins):
        d, f = ins.result, self.is_f(ins.result)
        dst = self.def_reg(d, F0 if f else T8)
        (self.into_f if f else self.into)(ins.arg1, dst)
        self.commit(d, dst)

    def div_pow2(self, op, dst, ra, b):
        """x / 2^k and x % 2^k with C (truncating) semantics (P13)."""
        k = b.bit_length() - 1
        if k == 0:
            self.emit(f"move {dst}, {ra}" if op == "/" else f"li {dst}, 0")
            return
        self.emit(f"sra {V1}, {ra}, 31")
        self.emit(f"srl {V1}, {V1}, {32 - k}")
        self.emit(f"addu {V1}, {ra}, {V1}")
        if op == "/":
            self.emit(f"sra {dst}, {V1}, {k}")
        else:
            self.emit(f"li {T9}, {-b}")
            self.emit(f"and {V1}, {V1}, {T9}")
            self.emit(f"subu {dst}, {ra}, {V1}")

    def int_binary(self, ins):
        """Integer a op b -> d: immediates where they fit, P12 sequences otherwise."""
        op, a, b, d = ins.op, ins.arg1, ins.arg2, ins.result
        op = "+" if op == "+p" else op                  # a pointer add is an ordinary add
        if isinstance(b, int):
            b = wrap32(b)
        dst = self.def_reg(d, T8)
        ra = self.use(a, T8)
        if op in ("/", "%") and isinstance(b, int) and b >= 1 and b & (b - 1) == 0:
            self.div_pow2(op, dst, ra, b)
        elif op in ("<<", ">>") and isinstance(b, int):
            self.emit(f"{'sll' if op == '<<' else 'sra'} {dst}, {ra}, {b & 31}")
        elif isinstance(b, int) and ((op == "+" and fits16(b)) or (op == "-" and fits16(-b))):
            self.emit(f"addiu {dst}, {ra}, {b if op == '+' else -b}")
        elif isinstance(b, int) and op in ("&", "|", "^") and 0 <= b <= 65535:
            self.emit(f"{REG_OP[op]}i {dst}, {ra}, {b}")
        elif isinstance(b, int) and op == "<" and fits16(b):
            self.emit(f"slti {dst}, {ra}, {b}")
        else:
            self.int_reg_op(op, dst, ra, self.use(b, T9))
        self.commit(d, dst)

    def int_reg_op(self, op, dst, ra, rb):
        if op in REG_OP:
            self.emit(f"{REG_OP[op]} {dst}, {ra}, {rb}")
        elif op in ("<<", ">>"):
            self.emit(f"{'sllv' if op == '<<' else 'srav'} {dst}, {ra}, {rb}")
        elif op in ("/", "%"):
            self.emit(f"div {ra}, {rb}")
            self.emit(f"{'mflo' if op == '/' else 'mfhi'} {dst}")
        elif op in ("<", ">=", ">", "<="):
            x, y = (ra, rb) if op in ("<", ">=") else (rb, ra)
            self.emit(f"slt {dst}, {x}, {y}")
            if op in (">=", "<="):
                self.emit(f"xori {dst}, {dst}, 1")
        elif op == "==":
            self.emit(f"subu {dst}, {ra}, {rb}")
            self.emit(f"sltiu {dst}, {dst}, 1")
        else:                                              # !=
            self.emit(f"subu {dst}, {ra}, {rb}")
            self.emit(f"sltu {dst}, $zero, {dst}")

    def unary(self, ins):
        op, a, d = ins.op, ins.arg1, ins.result
        if op == "negf":
            fa, dst = self.use_f(a, F0), self.def_reg(d, F0)
            self.emit(f"neg.s {dst}, {fa}")
        elif op == "i2f":
            ra, dst = self.use(a, T8), self.def_reg(d, F0)
            self.emit(f"mtc1 {ra}, {dst}")
            self.emit(f"cvt.s.w {dst}, {dst}")
        elif op == "f2i":
            fa = self.use_f(a, F0)
            self.emit(f"trunc.w.s {F30}, {fa}")
            dst = self.def_reg(d, T8)
            self.emit(f"mfc1 {dst}, {F30}")
        else:
            ra, dst = self.use(a, T8), self.def_reg(d, T8)
            if op == "neg":
                self.emit(f"subu {dst}, $zero, {ra}")
            elif op == "compl":
                self.emit(f"nor {dst}, {ra}, $zero")
            elif op == "not":
                self.emit(f"sltiu {dst}, {ra}, 1")
            elif op in ("p2i", "i2p"):                       # same bits
                self.emit(f"move {dst}, {ra}")
            else:                                          # i2c
                self.emit(f"sll {dst}, {ra}, 24")
                self.emit(f"sra {dst}, {dst}, 24")
        self.commit(d, dst)

    def float_binary(self, ins):
        op, a, b, d = ins.op, ins.arg1, ins.arg2, ins.result
        fa, fb = self.use_f(a, F0), self.use_f(b, F2)
        if op in FLOAT_ARITH:
            dst = self.def_reg(d, F0)
            self.emit(f"{FLOAT_ARITH[op]} {dst}, {fa}, {fb}")
        else:                                              # comparison giving 0/1
            cmp_, swap, neg = FCMP[op[:-1]]
            if swap:
                fa, fb = fb, fa
            dst, lab = self.def_reg(d, T8), f"__c{next(self.counter)}"
            self.emit(f"{cmp_} {fa}, {fb}")
            self.emit(f"li {dst}, {0 if neg else 1}")
            self.emit(f"bc1t {lab}")
            self.emit(f"li {dst}, {1 if neg else 0}")
            self.out.append(f"{lab}:")
        self.commit(d, dst)

    def cond_jump(self, ins):
        rel, a, b, target = ins.op[2:], ins.arg1, ins.arg2, ins.result
        if rel.endswith("f"):
            cmp_, swap, neg = FCMP[rel[:-1]]
            fa, fb = self.use_f(a, F0), self.use_f(b, F2)
            if swap:
                fa, fb = fb, fa
            self.emit(f"{cmp_} {fa}, {fb}")
            self.emit(f"{'bc1f' if neg else 'bc1t'} {target}")
            return
        ra = self.use(a, T8)
        if isinstance(b, int) and wrap32(b) == 0 and rel in BRANCH_ZERO:
            self.emit(f"{BRANCH_ZERO[rel]} {ra}, {target}")
        else:
            self.emit(f"{BRANCH[rel]} {ra}, {self.use(b, T9)}, {target}")

    # ---- memory ------------------------------------------------------------
    def address(self, base, off):
        """(element type, 'disp(reg)') of base[off]; off is in bytes. May emit
        address code using $t9 and $v1."""
        info, a = self.info, self.alloc
        disp = 0
        if base in a.arrays:
            et, reg, disp = info.array_type[base], "$sp", a.arrays[base]
        elif info.is_vreg(base) or info.is_global_scalar(base):     # holds a pointer
            pt = info.vtype.get(base) or info.globals.get(base, ("str",))[0]
            et, reg = info.array_type.get(base) or ir_elem(pt), self.use(base, V1)
        elif base in info.globals:                                  # global array
            et, reg = info.globals[base][0], V1
            self.emit(f"la {V1}, g_{base}")
        else:                                                       # string literal
            et, reg = "char", V1
            self.emit(f"la {V1}, {base}")
        if isinstance(off, int) and fits16(disp + off):
            return et, f"{disp + off}({reg})"
        self.emit(f"addu {V1}, {reg}, {self.use(off, T9)}")
        return et, f"{disp}({V1})"

    def gen_load(self, ins):
        et, mem = self.address(ins.arg1, ins.arg2)
        d, f = ins.result, et == "float"
        dst = self.def_reg(d, F0 if f else T8)
        self.emit(f"{'lwc1' if f else 'lb' if et == 'char' else 'lw'} {dst}, {mem}")
        self.commit(d, dst)

    def gen_store(self, ins):
        et, mem = self.address(ins.result, ins.arg2)
        if et == "float":
            self.emit(f"swc1 {self.use_f(ins.arg1, F0)}, {mem}")
        else:
            self.emit(f"{'sb' if et == 'char' else 'sw'} {self.use(ins.arg1, T8)}, {mem}")

    # ---- calls and return --------------------------------------------------
    def gen_call(self, ins):
        """Inline syscalls, runtime routines and user functions (P7)."""
        name, args, d = ins.arg1, ins.arg2, ins.result
        if name in INLINE:
            self.into(args[0], "$a0")
            self.emit(f"li $v0, {SYSCALL[name]}")
            self.emit("syscall")
        elif name == "sbrk":                                 # syscall 9: $v0 = start of the new block
            self.into(args[0], "$a0")
            self.emit("li $v0, 9")
            self.emit("syscall")
            if d is not None:
                self.commit(d, "$v0")
        elif name in ("sqrt", "fabs"):
            src = self.use_f(args[0], F0)
            dst = self.def_reg(d, F0) if d is not None else F0
            self.emit(f"{'sqrt.s' if name == 'sqrt' else 'abs.s'} {dst}, {src}")
            if d is not None:
                self.commit(d, dst)
        elif name == "print_float":
            self.into_f(args[0], "$f12")
            self.emit("jal __print_float")
        elif name in ("read_int", "read_char", "read_float", "read_str", "atoi", "at_eof"):
            if args:
                self.into(args[0], "$a0")
            self.emit(f"jal __{name}")
            if d is not None:
                self.commit(d, F0 if name == "read_float" else "$v0")
        else:
            for k, x in enumerate(args):                    # stack arguments first
                if k >= 4:
                    f = self.is_f(x)
                    r = self.use_f(x, F0) if f else self.use(x, T8)
                    self.emit(f"{'swc1' if f else 'sw'} {r}, {(k - 4) * 4}($sp)")
            for k, x in enumerate(args[:4]):
                if self.is_f(x):
                    self.into_f(x, f"$f{12 + 2 * k}")
                else:
                    self.into(x, f"$a{k}")
            self.emit(f"jal f_{name}")
            if d is not None:
                self.commit(d, F0 if self.is_f(d) else "$v0")

    def gen_return(self, ins, last):
        if ins.arg1 is not None:
            if self.func.ret == "float":
                self.into_f(ins.arg1, F0)
            else:
                self.into(ins.arg1, "$v0")
        if not last:
            self.emit(f"j {self.ret_label}")
            self.ret_used = True
