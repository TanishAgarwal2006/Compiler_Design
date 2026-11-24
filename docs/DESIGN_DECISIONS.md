# Design decisions, defaults and IR semantics

Why the compiler is built the way it is. Design decisions are numbered D1 to D10, back-end decisions P1 to P16 and language extensions F1 to F3; the table in each section says where a choice comes from (the assignment, or a default chosen where the assignment said nothing). A default can be changed without redesigning anything unless noted.

## Scope assumptions

| Topic | Assumption | Source |
| --- | --- | --- |
| Source language | A subset of C. Required: arithmetic/logical/bitwise operators, `if`/`else`, `for`, `while`, `do`-`while`, `int` and `char` arrays, multi-dimensional arrays, `printf`/`scanf`, functions with arguments, recursion, `goto`/`break`/`continue`, command line input, `typedef`. | assignment |
| Cheap extras kept | `float`, `switch`, `until`/`do`-`until`, ternary, compound assignment and `++`/`--`, `enum`, `const`, `sizeof`, `bool`/`true`/`false`, casts, global variables with constant initialisers. | D6, D12 |
| Out of scope | pointers to arrays or structs, function pointers, `->`, `new`/`delete`, `union`, classes and access specifiers, structs as parameters or results, nested structs, lambdas beyond the simple form (by-value captures, called by name), references, file I/O, user-defined variadic functions. Most still **parse** and the semantic pass reports `unsupported feature: ...`; references, templates and pointers to arrays are syntax errors, and file I/O names are undeclared. | D12 |
| Target | MIPS (SPIM or MARS syscalls), implemented in Python; PLY for lexer and parser only. Phase 3 code never imports PLY. | assignment |

## Design assumptions

| Topic | Decision | Source |
| --- | --- | --- |
| Pass structure | A separate semantic pass annotates the AST; a second pass generates TAC. Not one-pass inside the parser. | D1 |
| Control flow | Labels with inherited true/false/next (Lecture 27). No backpatching (explained as the alternative in the report). | D2 |
| IR form | Quadruples as Python objects, printed as readable text, one instruction per line. | D3 |
| IR file | Self-describing: `.data` section, per-function header with params, locals and a type for every temp. | D4 |
| Arrays | Row-major; the IR index is an explicit byte offset. | D5 |
| Types | `int` 4 bytes, `char` 1 byte (signed), `float` 4 bytes (IEEE single), `void`. `char` promotes to `int` in expressions and narrows on store; `int`/`float` mix through explicit `i2f`/`f2i`. | D6 |
| `typedef` | Purely semantic; aliases are resolved in the symbol table and never appear in the IR. | D7 |
| `printf`/`scanf` | Lowered at compile time to intrinsics (`print_int`, `read_int`, ...) by parsing the constant format string. | D8 |
| Command line | `int main(int argc, char *argv[])` with an `atoi` intrinsic. | D9 |
| Verification | A Python TAC interpreter executes the IR; output is diffed against gcc (gcc is used only for checking, never by the compiler). | D10 |

## Defaults (where the assignment said nothing)

| Topic | Default | Why |
| --- | --- | --- |
| `double`, `short`, `long`, `signed`, `unsigned`, `bool` | `double` is an alias of 32-bit `float`; the others are plain `int`. `bool` is an `int` too, but converting anything into it gives 0 or 1 (`BOOL == INT` for type checks; a flag on the type triggers the `!= 0`). | Simplest textbook option; one float width. `b++`/`b += 5` on a bool are not normalised. |
| `str` IR type | `char *` strings are a 4-byte address type `str` in the IR (`argv` is `str argv[]`). | The base IR only lists `int\|char\|float`; strings and `argv` need an address type. |
| `printf`/`scanf` formats | Must be string literals using only `%d %i %c %f %s %%`; no width, precision or length modifiers. `printf` cannot be used as a value. | Keeps lowering a simple one-specifier-one-call rule. |
| `scanf` result | If the value is used: the number of conversions completed; -1 if EOF came before the first one. EOF is detected with the `at_eof` intrinsic before each conversion. An input mismatch (letters for `%d`) is not detected. If the value is discarded, the code is unchanged (no extra calls). | `read_*` return a value, not a status; `at_eof` is one small routine. |
| `scanf(" %c")` | White space before `%c` is skipped by a small loop in the generated code. | Matches gcc behaviour. |
| Evaluation order | Function arguments are evaluated left to right. | C leaves it unspecified; tests must not depend on it. |
| Declaration order | Names must be declared before use; prototypes are accepted. | Textbook one-pass scoping (Lecture 24). |
| `static` | Ignored on globals and functions. On locals the variable moves to the data area as `<function>__<name>` (made unique), its constant initialiser is evaluated once, and it keeps its value across calls. | Locked scope said static locals are out. |
| `main` | Accepts `main()`, `main(void)`, `main(int argc, char *argv[])`, returning `int` or `void`. | Covers the required command line feature. |
| Names | Shadowed variables get unique IR names (`x`, `x.1`, `x.2`); temps are `t1...` per function; labels `L1...` unique per file; source labels `L_<function>_<name>`. Temps and string labels never collide with variable names. | Flat locals list for Phase 4. |
| Storage | Offsets aligned to 4 bytes (a `char` still takes 4); frame size counts parameters and locals, not temporaries; globals laid out from offset 0. | Simple word-aligned frames for MIPS. |
| Constants | Folded when both operands are literals (also array sizes, `enum`, `sizeof`, `case` values). Division by a constant zero is a compile error. | Textbook constant folding. |
| Implicit return | A function whose last instruction is not a `return` gets one (`return`, `return 0` or `return 0.0`). | No function falls off its end. |
| Dead jumps | `goto L; L:` pairs are left in the IR. | Phase 4 optimiser removes them. |
| Array parameters | A whole array, a string literal or one row of a 2-D array (`f(m[1])`) may be passed; rows are passed as their address. | Matches C, where a row decays to a pointer. |
| Out-of-range index | Accepted, not diagnosed, as in C. | Undefined behaviour in C. |
| IR text details | Infinity in a float constant is `1e999`; char constants are written as integer codes; string literals use C-style escapes. | Unambiguous, easy to parse. |

## Interpreter semantics assumed (the executable specification of the IR)

32-bit two's-complement `int` with wrap-around; division truncates toward zero
and `%` takes the sign of the dividend; shifts use the low 5 bits and `>>` is
arithmetic; `char` is signed 8-bit; every `float` result is rounded to IEEE
single precision; `print_float` prints like C's `%f` (6 decimals); `f2i`
truncates toward zero; uninitialised locals read as 0 (undefined in C, tests
must not rely on it); exit status is `main`'s return value; the interpreter
stops after 50 million steps by default (`--max-steps=N`).

## Environment and testing assumptions

- Python 3.10 or newer; PLY 3.11 or newer is the only third-party package.
- gcc is needed only to generate or re-check `.expected` files and as the
  fallback oracle in `run.sh`; the compiler itself never calls it.
- Phase 4 runs on SPIM 8.0 (`apt install spim`). Without it `run.sh` falls back to the TAC interpreter and `tools/mini_mips.py` is a small emulator for the generated code.
- Test programs for phase 3 are written free of undefined behaviour so gcc is
  a fair oracle. `until`/`do`-`until` are not C, so `until_loops.c` has a
  hand-written `.expected`.
- Every lexical, syntax or semantic error means exit code 1 and no IR file.
  Panic-mode recovery means a syntax error can yield a partial tree, so the
  semantic pass is never run after one.
- `logs/`, `out/`, `bin/`, `venv/`, `__pycache__/`, `parsetab.py` and
  `parser.out` are generated and git-ignored.

## Known limitations

`scanf` does not detect an input mismatch; array bounds are not checked (neither by the compiler nor by the interpreter); mixing non-exact double literals into float arithmetic can differ from gcc in the last digit. The full list of deviations and assumptions is [ASSUMPTIONS.md](ASSUMPTIONS.md); the contract between phase 3 and phase 4 is in `src/phase3_intermediate_code/README.md`.

## Back-end decisions

| # | Decision | Why |
| --- | --- | --- |
| P1 | Optimise the in-memory `IRModule`; `main.py` runs `generate -> optimize -> mips`. Optimised IR can be printed (`--opt-tac`) and executed by `tac_interpreter.py`. | Optimiser tested without a simulator. |
| P2 | Levels **-O0** (no TAC opts, every variable in a stack slot), **-O1** (default: TAC opts + graph colouring), **-O2** (+ CSE incl. loads, + LICM). | Bisect bugs by level; before/after numbers for README. |
| P3 | Driver flags: `-o x.ir` writes IR, `-o x.s` or `-S x.s` writes assembly (extension decides); `-O0/-O1/-O2`; `--opt-tac` prints optimised IR; `--stats` prints optimiser counters + static instruction counts. Existing `--tac -o x.ir` behaviour must not change (unit tests use it). | Backward compatible. |
| P4 | Executable `bin/compiler` (a launcher script for `src/main.py`). | Assignment: makefile builds the executable. |
| P5 | Asm names: function `f_<name>`, global `g_<name>`, strings keep `strN`, IR labels unchanged, runtime routines `__name`. Entry stub: `main:` -> `jal f_main` -> `move $a0,$v0` (or `li $a0,0` for `void main`) -> `li $v0,17; syscall`. | User identifiers like `add`/`move` would break the assembler. |
| P6 | **Registers.** Int allocatable: `$t0-$t7` (caller-saved), `$s0-$s7` (callee-saved). Reserved: `$v0` return/syscall, `$a0-$a3` args, scratch `$t8 $t9 $v1`, `$at` assembler, `$sp $ra $zero`. Float, **even regs only**: allocatable `$f4 $f6 $f8 $f10` (caller-saved) and `$f20 $f22 $f24 $f26 $f28` (callee-saved); args `$f12 $f14 $f16 $f18`; return `$f0`; scratch `$f0 $f2 $f30`. | Leaves odd regs/pairs free for double math in the runtime. |
| P7 | **Calling convention.** Arg position k<4: int/char/str/address in `$a<k>`, float in `$f<12+2k>`. Position k>=4: caller stores at `(k-4)*4($sp)` (bottom of its frame); callee reads at `FRAME+(k-4)*4($sp)`. Return in `$v0` / `$f0`. Callee saves `$ra` only if it contains any `jal`, and every callee-saved reg it uses. Caller-saved regs are dead across calls (the allocator guarantees nothing live sits in them). | Simple, recursion-safe. |
| P8 | **Frame** (low to high address): outgoing stack args (4*(maxargs-4) if >4) \| local arrays (each 4-aligned) \| spill slots (4 B) \| saved callee regs \| saved `$ra`. Size rounded up to 8. No `$fp`. If size > 32000, use `li $t8,N; subu $sp,$sp,$t8`. | Fixed-size frames. |
| P9 | `print_int print_char print_str` are inline syscalls (1, 11, 4): they clobber only `$v0 $a0`, need no `$ra`, and do not count as calls for allocation. All other intrinsics are `jal __rt` routines that clobber only `$v0 $v1 $a0-$a3 $t8 $t9 $at $f0 $f2 $f12-$f18 $f30` (they count as calls for `$ra` saving but NOT for caller-saved clobber). | More allocatable registers. |
| P10 | Global scalars live only in memory (load/store around each use). Scalars are 4-byte words (even `char` scalars; narrowing via `i2c`). Char arrays are bytes. | Matches the IR. |
| P11 | Float constants via bit pattern: `li $t8,0x3fc00000; mtc1 $t8,$fd`. `f2i` = `trunc.w.s` + `mfc1`. `i2f` = `mtc1` + `cvt.s.w`. Float compare: `c.eq.s/c.lt.s/c.le.s` + `bc1t/bc1f` (swap operands for `>`/`>=`; `!=` = not-eq so NaN gives true). | Exact, parser-independent. |
| P12 | Integer ops: `+`:`addu/addiu`, `-`:`subu`, `*`:`mul`, `/ %`: `div a,b` + `mflo/mfhi` (2-operand form, no zero-check pseudo), `& \| ^`: and/or/xor (+`andi/ori/xori` for 0..65535), shifts `sll/sra` (const) or `sllv/srav`, compare values: `<`:`slt`, `>`:`slt` swapped, `<=`:`slt swapped; xori 1`, `>=`:`slt; xori 1`, `==`:`subu; sltiu d,d,1`, `!=`:`subu; sltu d,$zero,d`. `neg`:`subu d,$zero,a`, `compl`:`nor d,a,$zero`, `not`:`sltiu d,a,1`, `i2c`:`sll 24; sra 24`. | No pseudo-op surprises. |
| P13 | Signed `x / 2^k` (k>=1): `sra t,x,31; srl t,t,32-k; addu t,x,t; sra d,t,k`. Signed `x % 2^k`: `t=` same bias as above; `u=x+t; and u,u,-(2^k) (via li); d=x-u`. | Exact C semantics. |
| P14 | Uninitialised locals live-in at function entry are zeroed in the prologue. | Deterministic (matches interpreter). |
| P15 | Register allocator: Chaitin/Briggs optimistic colouring; spill cost = (uses+defs) x 10^loopdepth / degree; a value live across a call may only get a callee-saved register; biased colouring toward copy partners; spilled values share stack slots (graph-coloured). `-O0` = every vreg spilled. | Real allocator; `-O0` falls out for free. |
| P16 | Input via own runtime on syscall 8; float print via own `__print_float`. | See section 3. |
| F1 | `static` local = data-area variable `<function>__<name>`, constant initialiser, never in the frame. | Same storage as a global, scoped like a local; no IR change. |
| F2 | `bool` = `BOOL` type that equals `INT` but carries a flag; `convert()` into it emits `!= 0` (or folds a constant). | One flag, no new IR type; every existing `== INT` check still holds. |
| F3 | `scanf` value (only when used): `at_eof` intrinsic before each conversion; count, or -1 if EOF before the first. | Cheap (no status plumbing in the runtime); discarded results keep the old code. |
