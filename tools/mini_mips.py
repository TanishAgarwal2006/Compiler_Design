"""Tiny MIPS emulator for our generated assembly (checks the allocator when SPIM is missing).

run(asm_text, args=(), stdin=b"") -> (stdout bytes, exit code)

Covers exactly the instructions mips_function.py emits. Runtime routines
(`jal __print_float`, `__read_int`, ...) are done in Python instead of running
the runtime assembly. Every return from a user function poisons the caller-saved
registers ($t0-$t7, $f4-$f10), so an allocator that keeps a value in one of them
across a call fails loudly. Not a replacement for SPIM, which stays the reference.
"""
import re
import struct

from phase3_intermediate_code.tac import to_f32

M = 0xFFFFFFFF
POISON = ["$t%d" % i for i in range(8)] + ["$f4", "$f6", "$f8", "$f10"]


def s32(v):
    v &= M
    return v - (1 << 32) if v & 0x80000000 else v


def bits_to_f(b):
    return struct.unpack("<f", struct.pack("<I", b & M))[0]


def f_to_bits(x):
    return struct.unpack("<I", struct.pack("<f", to_f32(x)))[0]


class Emu:
    def __init__(self, asm, args, stdin):
        self.mem, self.r, self.labels, self.prog = {}, {"$zero": 0}, {}, []
        self.brk = 0x10040000
        self.out, self.inp, self.hi, self.lo, self.cc = bytearray(), stdin, 0, 0, False
        self.load(asm.split("# ---- __peekc")[0])
        argv = 0x7ff00000
        self.r["$a0"], self.r["$a1"] = len(args) + 1, argv
        for k, a in enumerate(["prog.s"] + list(args)):
            self.store(argv + 4 * k, 4, 0x7f000000 + 64 * k)
            for i, c in enumerate(a.encode() + b"\0"):
                self.mem[0x7f000000 + 64 * k + i] = c
        self.r["$sp"], self.r["$ra"] = 0x7fffe000, -1

    def load(self, text):
        addr, data = 0x10010000, True
        for line in text.split("\n"):
            line = line.split("#")[0].strip()
            m = re.match(r"^([\w.$]+):\s*(.*)$", line)
            if m:
                line = m.group(2)
                self.labels[m.group(1)] = addr if data else len(self.prog)
            if not line:
                continue
            if line == ".data" or line == ".text":
                data = line == ".data"
            elif line.startswith("."):
                addr = self.directive(line, addr) if data else addr
            elif not data:
                self.prog.append(line)

    def directive(self, line, addr):
        d, _, rest = line.partition(" ")
        if d == ".align":
            return (addr + 3) // 4 * 4 if rest.strip() == "2" else addr
        if d == ".space":
            return addr + int(rest)
        if d == ".asciiz":
            s = bytes(rest.strip()[1:-1], "utf8").decode("unicode_escape").encode("latin1") + b"\0"
            for c in s:
                self.mem[addr] = c
                addr += 1
            return addr
        if d not in (".byte", ".word"):                 # runtime tables are never read here
            return addr
        size = 1 if d == ".byte" else 4
        for v in rest.split(","):
            v = v.strip()
            self.store(addr, size, self.labels[v] if v in self.labels else int(v, 0))
            addr += size
        return addr

    def store(self, a, n, v):
        for i in range(n):
            self.mem[a + i] = (v >> (8 * i)) & 255

    def fetch(self, a, n):
        return sum(self.mem.get(a + i, 0) << (8 * i) for i in range(n))

    def fv(self, x):
        """Float register content (registers hold raw 32-bit patterns)."""
        return bits_to_f(self.r.get(x, 0))

    def setf(self, x, val):
        self.r[x] = f_to_bits(val)

    def addr(self, op):
        m = re.match(r"^(-?\d+)\((\$\w+)\)$", op)
        if m:
            return int(m.group(1)) + s32(self.r.get(m.group(2), 0))
        return self.labels[op]

    def val(self, x):
        return s32(self.r.get(x, 0)) if x.startswith("$") else int(x, 0)

    def run(self):
        pc, steps = self.labels["main"], 0
        while True:
            steps += 1
            assert steps < 5_000_000, "step limit"
            ins = self.prog[pc]
            pc += 1
            op, _, rest = ins.partition(" ")
            a = [x.strip() for x in rest.split(",")] if rest else []
            if op == "syscall":
                v = self.r["$v0"]
                if v == 17:
                    return bytes(self.out), s32(self.r["$a0"]) & 255
                if v == 1:
                    self.out += str(s32(self.r["$a0"])).encode()
                elif v == 9:                     # sbrk: a fresh, zeroed block (the memory dict reads 0 by default)
                    self.r["$v0"] = self.brk
                    self.brk += (s32(self.r["$a0"]) + 7) // 8 * 8
                elif v == 11:
                    self.out.append(self.r["$a0"] & 255)
                elif v == 4:
                    p = s32(self.r["$a0"])
                    while self.mem.get(p, 0):
                        self.out.append(self.mem[p])
                        p += 1
                continue
            if op == "jal" or op == "j" or op == "jr":
                if op == "jr":
                    pc = s32(self.r["$ra"])
                    for p in POISON:
                        self.r[p] = 0xDEAD
                elif op == "jal" and a[0].startswith("__"):
                    self.runtime(a[0])
                else:
                    if op == "jal":
                        self.r["$ra"] = pc
                    pc = self.labels[a[0]]
                continue
            tgt = self.step(op, a)
            if tgt:
                pc = self.labels[tgt]

    def runtime(self, name):
        r = self.r
        if name == "__print_float":
            self.out += ("%f" % self.fv("$f12")).encode()
        elif name in ("__read_int", "__read_float", "__atoi"):
            src = self.inp if name != "__atoi" else b""
            if name == "__atoi":
                p, s = s32(r["$a0"]), b""
                while self.mem.get(p, 0):
                    s, p = s + bytes([self.mem[p]]), p + 1
                src = s
            tok = re.match(rb"\s*([+-]?\d*\.?\d*(?:[eE][+-]?\d+)?)", src)
            self.inp = self.inp[tok.end():] if name != "__atoi" else self.inp
            t = tok.group(1) or b"0"
            if name == "__read_float":
                self.setf("$f0", float(t))
            else:
                r["$v0"] = s32(int(float(t)) if b"." in t else int(t))
        elif name == "__at_eof":
            self.inp = self.inp.lstrip()
            r["$v0"] = int(not self.inp)
        else:
            raise AssertionError(name)
        for p in ("$a0", "$a1", "$a2", "$a3", "$t8", "$t9", "$v1", "$f12", "$f14", "$f2"):
            r[p] = 0

    def step(self, op, a):
        r, v = self.r, self.val
        w = lambda x: r.__setitem__(a[0], s32(x))
        if op == "li":
            w(int(a[1], 0))
        elif op == "la":
            w(self.labels[a[1]])
        elif op == "move":
            w(v(a[1]))
        elif op == "mov.s":
            r[a[0]] = r.get(a[1], 0)
        elif op in ("addu", "addiu"):
            w(v(a[1]) + v(a[2]))
        elif op == "subu":
            w(v(a[1]) - v(a[2]))
        elif op == "mul":
            w(v(a[1]) * v(a[2]))
        elif op in ("and", "andi"):
            w(v(a[1]) & v(a[2]))
        elif op in ("or", "ori"):
            w(v(a[1]) | v(a[2]))
        elif op in ("xor", "xori"):
            w(v(a[1]) ^ v(a[2]))
        elif op == "nor":
            w(~(v(a[1]) | v(a[2])))
        elif op in ("sll", "sllv"):
            w(v(a[1]) << (v(a[2]) & 31))
        elif op == "srl":
            w((v(a[1]) & M) >> (v(a[2]) & 31))
        elif op in ("sra", "srav"):
            w(v(a[1]) >> (v(a[2]) & 31))
        elif op in ("slt", "slti"):
            w(v(a[1]) < v(a[2]))
        elif op in ("sltu", "sltiu"):
            w((v(a[1]) & M) < (v(a[2]) & M))
        elif op == "div":
            x, y = v(a[0]), v(a[1])
            q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
            self.lo, self.hi = q, x - q * y
        elif op == "mflo":
            w(self.lo)
        elif op == "mfhi":
            w(self.hi)
        elif op in ("lw", "lb", "lwc1"):
            x = self.fetch(self.addr(a[1]), 1 if op == "lb" else 4)
            if op == "lwc1":
                r[a[0]] = x
            else:
                w(s32(x << 24) >> 24 if op == "lb" else x)
        elif op in ("sw", "sb", "swc1"):
            x = r.get(a[0], 0) if op == "swc1" else v(a[0])
            self.store(self.addr(a[1]), 1 if op == "sb" else 4, x)
        elif op in ("beq", "bne", "blt", "ble", "bgt", "bge"):
            x, y = v(a[0]), v(a[1])
            ok = {"beq": x == y, "bne": x != y, "blt": x < y, "ble": x <= y, "bgt": x > y, "bge": x >= y}[op]
            return a[2] if ok else None
        elif op in ("bltz", "blez", "bgtz", "bgez"):
            x = v(a[0])
            return a[1] if {"bltz": x < 0, "blez": x <= 0, "bgtz": x > 0, "bgez": x >= 0}[op] else None
        elif op in ("add.s", "sub.s", "mul.s", "div.s"):
            x, y = self.fv(a[1]), self.fv(a[2])
            self.setf(a[0], {"add.s": x + y, "sub.s": x - y, "mul.s": x * y, "div.s": x / y if y else float("inf")}[op])
        elif op == "sqrt.s":
            self.setf(a[0], self.fv(a[1]) ** 0.5)
        elif op == "abs.s":
            self.setf(a[0], abs(self.fv(a[1])))
        elif op == "neg.s":
            self.setf(a[0], -self.fv(a[1]))
        elif op in ("c.eq.s", "c.lt.s", "c.le.s"):
            x, y = self.fv(a[0]), self.fv(a[1])
            self.cc = {"c.eq.s": x == y, "c.lt.s": x < y, "c.le.s": x <= y}[op]
        elif op in ("bc1t", "bc1f"):
            return a[0] if self.cc == (op == "bc1t") else None
        elif op == "mtc1":
            r[a[1]] = v(a[0]) & M
        elif op == "mfc1":
            w(r.get(a[1], 0))
        elif op == "cvt.s.w":
            self.setf(a[0], float(s32(r.get(a[1], 0))))
        elif op == "trunc.w.s":
            r[a[0]] = int(self.fv(a[1])) & M
        else:
            raise AssertionError(f"unknown instruction {op} {a}")
        return None


def run(asm, args=(), stdin=b""):
    return Emu(asm, args, stdin).run()
