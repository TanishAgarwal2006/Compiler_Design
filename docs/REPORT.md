# Compiler Design Project: Report

A compiler for a C subset to MIPS (SPIM 8.0), written in Python with PLY, built in four phases.
This report follows the pipeline; the feature matrix is [FEATURES.md](FEATURES.md), the language definition and its deviations from C are in [PROJECT_DESCRIPTION.md](PROJECT_DESCRIPTION.md).

## 1. Overview

| | |
| --- | --- |
| Source language | structured C subset: `int char float bool`, arrays, pointers, structs, functions, recursion, `printf`/`scanf`, `malloc`, simple lambdas, `until` loops |
| Intermediate representation | three-address code (quadruples), printable and executable (the TAC interpreter) |
| Target | MIPS assembly for SPIM 8.0 |
| Implementation | Python 3.10+, PLY (lexer and parser only) |
| Status | all four phases complete and verified end to end; all tests pass (section 7) |

```text
source.c -> Lexer -> Parser -> Semantic analysis -> TAC generator -> Optimiser -> Register allocator -> MIPS generator -> prog.s
            tokens    AST       typed, annotated AST   TAC            better TAC    registers / frames    + runtime library
```

`src/main.py` is the only driver. Every phase appends its errors to a shared list and the driver stops after the first phase that reported one (exit code 1, no output file). The TAC interpreter is the oracle of the intermediate code; gcc is the oracle of program output.

## 2. Phase 1: lexical analysis (`src/phase1_lexical_analysis/`)

A PLY lexer with exclusive states for comments, strings and character constants. It recognises keywords, identifiers, integers (decimal, hex, octal, binary), floats (plain, exponent, leading dot, `f` suffix), string and char literals with escapes, all operators and delimiters, line and block comments, and preprocessor lines (consumed, not expanded).
Nine lexical errors are reported with the line number: unterminated comment, string or character constant, empty or multi-character constant, illegal character, bad octal digit, malformed float, unknown directive. A fresh lexer is built for every input so no state leaks between files. `typedef` names are fed back by the driver so that later uses become `TYPENAME` tokens.

## 3. Phase 2: syntax analysis (`src/phase2_syntax_analysis/`)

An LALR grammar in `parser.py` builds dataclass AST nodes (`ast_nodes.py`). Precedence is declared from assignment up to postfix operators; the only conflict PLY reports is the dangling `else`, resolved by attaching `else` to the nearest `if`.
Error recovery is panic mode: the productions `statement : error SEMI` and `external_declaration : error SEMI` discard tokens up to the next `;` and resume, so one mistake is reported once and the rest of the file is still checked. A tree built after an error is never analysed further.
`common/symbol_classifier.py` classifies every identifier (variable, function, parameter, type) with its scope.
Classes, access labels, inheritance and `new`/`delete` parse (the grammar covers a C++-flavoured subset) but are rejected in phase 3.

## 4. Phase 3: semantic analysis and three-address code (`src/phase3_intermediate_code/`)

**Semantic analysis** (`semantic_analyzer.py`, `symbol_table.py`, `type_system.py`) walks the AST once, in source order, builds the scoped symbol table with sizes and offsets, applies the C conversions (`char` promotes to `int`, `int` converts to `float`, pointer rules), folds constants (array sizes, `enum`, `sizeof`, `case` values) and reports every error with its line. More than 100 distinct errors are checked, each with its own invalid program. The analyser annotates the tree (`.ctype`, `.const_value`, `.symbol`) so the generator never re-derives anything.
Three features are implemented here, before code generation, which keeps the IR small:
- **lambdas:** `auto f = [k](int x) {...};` is lifted to a global function whose parameters are the lambda parameters followed by the captured values (copied into hidden locals at the definition, the C++ by-value rule); the call `f(5)` is rewritten to pass them;
- **structs:** scalar replacement; `struct P p` becomes one variable `p.x`, `p.y`, ... and struct assignment becomes member-wise copies;
- **address-taken scalars:** a variable whose address is taken (`&x`) is "boxed", i.e. lives in memory so it has an address.

**TAC generation** (`ir_generator.py`, `tac.py`): quadruples as Python objects with a readable text form that also serves as the IR file (a `.data` section, per function the parameters, locals and the type of every temporary). Control flow uses labels with inherited true/false/next targets, no backpatching. Arrays are row-major with an explicit byte offset in the IR. `printf` and `scanf` are lowered at compile time to intrinsics (`print_int`, `read_int`, ...) by parsing the constant format string. Pointers add the typed operations `+p`, `p2i`, `i2p`. `malloc`, `calloc`, `realloc` and `free` are a small C prelude (a first-fit free list) over the `sbrk` intrinsic, appended to programs that mention them.

**TAC interpreter** (`tac_interpreter.py`): a loader, checker and runner for the IR with exact C semantics (32-bit wrap-around, truncating division, signed 8-bit `char`, every float result rounded to single precision, `%f` printing as C does). Because it can run any IR, the optimiser is tested without a simulator: unoptimised and optimised IR must print the same as gcc.

Example: `a = b + c * d; if (a < 20) a = 1;` (`bin/compiler x.c --tac`):

```text
t1 = c * d
t2 = b + t1
a = t2
if a < 20 goto L1
goto L2
L1:
    a = 1
L2:
```

## 5. Phase 4: optimisation and MIPS generation (`src/phase4_optimization_codegen/`)

**Optimiser** (`optimizer.py`, `inliner.py`). `-O0` does nothing; `-O1` runs, in rounds until nothing changes: CFG clean-up (jump threading, unreachable blocks, branch inversion), local optimisation (constant folding, algebraic simplification and strength reduction such as `x * 8` to a shift and exact shift sequences for signed `/` and `%` by powers of two), global constant and copy propagation, and dead-code removal. `-O2` adds common-subexpression elimination (loads included), loop-invariant code motion (dominators and natural loops from `ir_utils.py`), inlining of functions of at most 15 instructions, and self tail calls turned into jumps. Only scalar virtual registers are renamed or removed; arrays, globals and address-taken scalars are memory, and every store is assumed to change any load.
Before and after (`bin/compiler x.c --opt-tac -O1`): for `c = 2 * 3 + 4; ... s += a * b + i;` with `a = 4`, `b = 6` the constant `c` becomes `param 10` in the call to `print_int`, `a * b` becomes `i + 24`, and the temporaries and copies of the constants disappear. `--stats` prints the counters (folded, propagated, dead, jumps removed, hoisted, inlined, tail calls) and the static instruction count of every function.

**Register allocation** (`register_allocator.py`, `frame.py`). Chaitin/Briggs optimistic graph colouring over the liveness computed in `ir_utils.py`. Allocatable integer registers `$t0-$t7` and `$s0-$s7`, floats `$f4-$f10` and `$f20-$f28`. A value live across a call to a user function may only use a callee-saved register. The spill cost is (uses + defs) x 10^loop depth / degree, copies bias the colouring, and spilled values that are never live together share a stack slot. At `-O0` every value has its own slot.
**Frame and calling convention.** Frame from low to high address: outgoing stack arguments, local arrays, spill slots, saved callee-saved registers, `$ra`; size rounded to 8, no `$fp`. The first four arguments are in `$a0-$a3` (floats `$f12-$f18`), the rest on the stack; the result is in `$v0` or `$f0`.

**Instruction selection** (`mips_function.py`, `mips_generator.py`). One `FunctionGen` per function with scratch registers (`$t8 $t9 $v1 $f0 $f2 $f30`) that are never allocated. Float constants are loaded from their bit pattern; comparisons use `c.eq.s`/`c.lt.s`/`c.le.s` with `bc1t`/`bc1f`; division uses the two-operand `div` form. Names: `f_<function>`, `g_<global>`, `__<runtime routine>`.

**Runtime library** (`mips_runtime.py`). SPIM's `read_int` consumes a whole line, so `scanf("%d %d")` cannot be built on it, and SPIM's float print differs from C. The runtime therefore reads input with syscall 8 into a buffer and provides `__read_int/float/char/str`, `__atoi`, `__print_float` (exact C `%f`: six digits, round half to even, `inf`, `nan`, values above 2^31 through a base-10^9 digit array) and `__print_pad`. A routine clobbers only a fixed register set, so it never counts as a call for the allocator.

**Problems met while building it:** SPIM's `.asciiz` prints `\\` as two backslashes (strings with a backslash are emitted as `.byte` lists); a stale `.pyc` can hide an edit of the generated runtime source; a parameter that is dead on entry must not get an incoming-argument move, because it can overwrite a live parameter that shares its register.

## 6. Testing strategy

1. **IR first.** Every valid program is run through the TAC interpreter and compared with gcc before any assembly exists; the optimiser is then checked against the interpreter, the MIPS output against gcc on SPIM.
2. **Three levels.** `ALL_LEVELS=1 ./run.sh` runs every valid program at -O0, -O1 and -O2, so a bug is located by level (`OPT=-O0`, `NOPASS=inline`, `--ir`).
3. **Expected output comes from gcc** (g++ for lambdas), never typed by hand; tests avoid undefined behaviour.
4. **One invalid program per error message**, each matched to its message text.
5. **Every bug becomes a permanent test** before it is fixed.

## 7. Results

| Check | Result |
| --- | --- |
| `make test` | 310 cases and 117 unit tests pass |
| `ALL_LEVELS=1 ./run.sh` | 400 checks pass (121 correct and edge programs x 3 levels equal gcc on SPIM; 37 incorrect programs rejected with all 206 expected errors; unit tests) |
| Runtime library | 18 harnesses on SPIM, including 328 float values against Python's `%f` |

Bugs fixed during development (all verified, each with a test): a Python traceback on deeply nested expressions, compile time growing with the square of the expression length, a spurious internal error for `scanf("%s", &n)`, constant float chains folded in double precision, and float literals not rounded to single precision when folded. Details are in [PROJECT_DESCRIPTION.md](PROJECT_DESCRIPTION.md) section 6.

## 8. Limitations

The generated program runs under SPIM's default limits: 16384 instructions, 64 KB static data, 256 KB stack, about 0.9 MB heap (the compiler warns). `double` is 32-bit and arguments are evaluated left to right. No struct parameters, `->`, function pointers, classes, references or file I/O; lambdas are called by name only. The full list is in [PROJECT_DESCRIPTION.md](PROJECT_DESCRIPTION.md) sections 3 and 7.

## 9. Commands

```bash
make && make test                     # build, unit and phase tests
ALL_LEVELS=1 ./run.sh                 # whole suite on SPIM at -O0, -O1, -O2
bash test/runtime/run_runtime_tests.sh
bin/compiler prog.c --all             # tokens, symbols, AST and semantic check;
bin/compiler prog.c -O2 -o prog.s && spim -quiet -file prog.s
make clean                            # removes bin/ out/ logs/ and caches
```
