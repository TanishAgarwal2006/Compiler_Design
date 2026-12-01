# Phase 4: Optimisation and MIPS Generation

![Back-end pipeline](../../docs/diagrams/backend-pipeline.svg)

Input: the `IRModule` from phase 3. Output: optimised TAC and a MIPS `.s` file for SPIM 8.0.
Driver: `src/main.py` (`generate -> optimize -> generate_mips`).

| File | Role |
| --- | --- |
| `ir_utils.py` | `FuncInfo` (what a name is), `defs_uses`, basic blocks, liveness, dominators, natural loops, `lower_calls` |
| `optimizer.py` | `optimize(module, level, stats)`: CFG cleanup, constant folding/propagation, algebraic simplification, DCE; at -O2 CSE and LICM |
| `inliner.py` | -O2: `inline_calls` (small functions) and `tail_calls` (self tail call to loop), run before the per-function passes |
| `register_allocator.py` | `colour(...)`: Chaitin/Briggs graph colouring, spill cost by loop depth, shared spill slots |
| `frame.py` | `Allocation` and the frame layout (outgoing args, arrays, spill slots, saved registers, `$ra`) |
| `mips_function.py` | `FunctionGen`: instruction selection for one function, prologue and epilogue |
| `mips_generator.py` | `generate_mips`: `.data`, entry stub, all functions, runtime |
| `mips_runtime.py` | runtime library in assembly: `__read_*`, `__atoi`, `__print_float`, `__print_pad` |

## Use

```bash
bin/compiler prog.c -O2 -o prog.s     # -O0, -O1 (default) or -O2
spim -quiet -file prog.s              # run it
bin/compiler prog.c --stats -O2       # optimiser counters and static instruction counts per function
bin/compiler prog.c --opt-tac -O2     # the optimised TAC (can be run with tac_interpreter.py)
bash test/runtime/run_runtime_tests.sh
```

## Optimiser (`optimizer.py`, `inliner.py`)

The levels exist so that a bug can be bisected: `-O0` runs nothing, `-O1` the local and global clean-ups, `-O2` adds the three expensive passes.

| Pass | Level | What it does |
| --- | --- | --- |
| constant folding, algebraic simplification, strength reduction | 1 | `2 * 3 + 4` becomes `10`; `x * 8` becomes a shift; `x / 2^k` and `x % 2^k` become exact shift sequences |
| copy and constant propagation (local and global) | 1 | replaces a name by the value it was copied from |
| dead-code removal | 1 | deletes instructions whose result is never read |
| control-flow clean-up | 1 | jump threading, unreachable blocks, branch inversion |
| common subexpressions (loads included) | 2 | a value computed twice in a block is computed once |
| loop-invariant code motion | 2 | moves computations that do not change inside a loop in front of it |
| inlining | 2 | functions of at most 15 instructions without arrays that never call themselves |
| self tail calls | 2 | `return f(...)` inside `f` becomes parameter assignments and a jump |

The passes run in rounds until nothing changes. Only scalar vregs are renamed or removed; arrays, globals and address-taken scalars are memory, and every store may change any load. `NOPASS=simplify_cfg,dce,licm,inline` (any of the pass names) switches passes off for debugging.

## Register allocation (`register_allocator.py`, `frame.py`)

Chaitin/Briggs optimistic graph colouring over the liveness of `ir_utils.py`. Allocatable: `$t0-$t7`, `$s0-$s7`, floats `$f4-$f10` and `$f20-$f28`. A value that lives across a call to a user function may only get a callee-saved register. Spill cost is (uses + defs) x 10^loop depth / degree; copies bias the colouring towards their partner; spilled values that are never live together share a stack slot. At `-O0` every value gets its own slot.

Frame, from low to high address: outgoing stack arguments, local arrays, spill slots, saved callee-saved registers, `$ra`; the size is rounded up to 8 and there is no `$fp`. The first four arguments travel in `$a0-$a3` (floats in `$f12-$f18`), the rest on the stack. Result in `$v0` or `$f0`.

## Instruction selection (`mips_function.py`, `mips_generator.py`)

One `FunctionGen` per function. Scratch registers `$t8 $t9 $v1 $f0 $f2 $f30` are never allocated. Names: functions `f_<name>`, globals `g_<name>`, runtime routines `__<name>`. The entry stub calls `f_main` and exits through syscall 17.
`mips_generator.py` also prints the warnings about SPIM's default limits (64 KB data, 16384 instructions, 256 KB stack) to stderr.

## Runtime library (`mips_runtime.py`)

Appended to every program. It exists because SPIM's `read_int` consumes a whole line (it cannot do `scanf("%d %d")`) and its float print differs from C: `__read_int/float/char/str`, `__atoi`, `__print_float` (exact C `%f`, round half to even, `inf`, `nan`, values above 2^31), `__print_pad`. Input is read with syscall 8 into a buffer. A runtime routine clobbers only `$v0 $v1 $a0-$a3 $t8 $t9 $at $f0 $f2 $f12-$f18 $f30`, so it never counts as a call for the allocator.

## Tests

`test/unit/test_optimizer.py` (optimiser, checked against the TAC interpreter), `test_runtime.py` and `test/runtime/` (runtime on SPIM),
`test_codegen.py` and `tools/run_spim.py` (whole programs on SPIM), `test_regalloc.py` (allocator), `test_inline_tail.py` (inlining, tail calls).
