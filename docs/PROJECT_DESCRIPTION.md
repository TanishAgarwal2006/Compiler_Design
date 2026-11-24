# Project description

What the compiler accepts, where it differs from C, how it was tested and what is known not to work.
Phase details are in the README of each phase folder (`src/phase*/README.md`); the feature-by-feature matrix is [FEATURES.md](FEATURES.md).

## 1. Goal

A compiler for a C subset that produces MIPS assembly for SPIM 8.0, built in four phases (lexer, parser, semantic analysis with three-address code, optimiser and MIPS back end).
Python with PLY (lexer and parser only); the intermediate code never depends on PLY.
The compiler never calls gcc; gcc is the oracle that creates the expected output of the tests.

## 2. The language

| Area | Accepted |
| --- | --- |
| Types | `int`, `char` (signed 8-bit), `float` (IEEE single), `bool` (0/1), `void`; `double`, `short`, `long`, `signed`, `unsigned` are aliases of `float` or `int`; `const`, `enum`, `typedef`, `struct` |
| Operators | arithmetic, relational, logical (short-circuit), bitwise, shifts, ternary `?:`, compound assignment, `++ --`, casts, `sizeof` |
| Statements | `if/else`, `for` (with a declaration in the header), `while`, `do-while`, `until`, `do-until`, `switch`, `goto`, `break`, `continue`, blocks with shadowing |
| Data | 1-D and multi-dimensional arrays of `int`/`char`/`float`, initialiser lists, string literals, global and `static` variables |
| Pointers | `&x`, `*p`, `p[i]`, `p + n`, `p - q`, `p++`, comparisons, `NULL`, `void *`, casts between pointer types, `int **pp`, pointer parameters and results, arrays of pointers |
| Structs | `struct`, `typedef struct`, arrays of structs, struct assignment, global and static structs (implemented by scalar replacement: each member becomes a variable) |
| Functions | parameters, return values, recursion (direct and mutual), array and row parameters, prototypes, `main(int argc, char *argv[])` |
| Dynamic memory | `malloc`, `calloc`, `realloc`, `free` (a C prelude on SPIM's `sbrk`, first-fit free list) |
| Lambdas | `auto f = [k](int x) { return x + k; };` called by name, by-value captures of scalars; lifted to a global function |
| Library | `printf`/`scanf` (`%d %i %c %f %s %%`), `atoi`, `putchar getchar puts exit abs sqrt fabs` |

Rejected with `unsupported feature`: classes and inheritance, function pointers, `union`, `new`/`delete`, user-defined variadic functions, struct parameters and results, nested structs, `->`, pointers to structs, lambdas that are passed, returned, stored or capture by reference. Syntax errors: references, templates, pointers to arrays. Undeclared names: file I/O, streams and the string library. `long long` is accepted as a plain `int`.

## 3. Deviations from C

- `double` has 32 bits (same as `float`). An unsuffixed literal such as `0.1` is therefore a float; gcc would compute it in double, so a program mixing such literals into float arithmetic can differ from gcc in the last digit.
- Function arguments are evaluated left to right (gcc: right to left). C leaves the order unspecified; the tests never depend on it.
- `printf` and `scanf` formats must be string literals with `%d %i %c %f %s %%`; no width, precision or flags. `printf` cannot be used as a value.
- `scanf` returns the number of conversions, or -1 at end of input. An input mismatch (letters for `%d`) is not detected.
- Names must be declared before use. Array bounds are not checked (undefined behaviour in C too). Uninitialised locals read as 0.
- Names such as `read_int`, `print_int` are reserved for the runtime and cannot be redefined (a clear error is reported).
- `sizeof(int *)` is 4 (MIPS), not 8.
- Signed overflow wraps (32-bit two's complement).

## 4. How the project grew

| Step | Result |
| --- | --- |
| Phases 1 and 2 | lexer and parser with error recovery, AST |
| Phase 3 | scopes, types, conversions, 100+ checks; TAC generator; TAC interpreter used as oracle |
| Phase 4 | optimiser (-O1, -O2), graph-colouring allocation, MIPS generation, runtime library |
| Extra features | simple lambdas (F1), structs by scalar replacement (F2), pointers including multi-level (F3), row passing and `malloc` family (F4) |
| Verification & testing | extensive edge-case and feature suites, regression suite, unit tests, and runtime harnesses (section 6) |

The decisions behind each step are in [DESIGN_DECISIONS.md](DESIGN_DECISIONS.md) (language defaults, IR semantics, back-end decisions P1 to P16).

## 5. SPIM limits

The generated program runs inside SPIM's default memory segments. They cannot be changed from the program:

| Segment | Default size | What it limits | Compiler behaviour |
| --- | --- | --- | --- |
| text | 64 KB = 16384 instructions | program size: about 600 lines of dense C at -O0, about 1400 at -O1 | warning when the program has more than 16000 instructions; `-O1`/`-O2` produce smaller code than `-O0` |
| static data | 64 KB | global arrays: `int big[17000]` crashes, 16000 works | warning above 60000 bytes; `spim -ldata 4000000` lifts it; `malloc` does not have the limit |
| stack | 256 KB | recursion depth and local arrays: about 10000 frames of a one-argument function at -O0 (24-byte frames), about 30000 at -O1/-O2 (8-byte frames) | warning for a frame above 200000 bytes |
| heap | about 0.9 MB | a `malloc` that needs more makes SPIM stop with `Can't expand data segment`; `spim -ldata 20000000` lifts it | none |

## 6. Verification

**Test suites** (all expected output comes from gcc, lambdas from g++, never typed by hand):

| Suite | Content | Count |
| --- | --- | --- |
| `test/features/NN_name/` | 22 feature suites; each has `correct*.c`, `edge*.c` (output equals gcc at -O0, -O1, -O2) and `incorrect*.c` (rejected, every error checked); see [../test/FEATURE_TESTS.md](../test/FEATURE_TESTS.md) | 50 valid programs, 37 rejected programs with 206 errors |
| `test/regression/` | older whole programs used by the unit tests: optimiser and register-allocator targets, scanf loops, argv, built-ins, scoping | 71 |
| `test/lexer`, `test/parser` | phase 1 and 2 programs | 13 and 18 |
| `test/unit`, `test/runtime` | unit tests, runtime harnesses on SPIM | 117 and 18 |

**Bugs found and fixed during development** (each has a permanent test):

| Bug | Cause and fix | Test |
| --- | --- | --- |
| Python traceback (`RecursionError`) on deeply nested or very long expressions | the driver used Python's default recursion limit; `main.py` now runs the compiler on a thread with a large stack and reports `error: input is too deeply nested or too long to compile` if even that overflows | `test/regression/deep_recursion.c` |
| Compile time grew with the square of the expression length (2000 terms did not finish) | `format_ast` rebuilt and re-joined strings at every level; it now appends to one list and caps the indentation at 40 levels (5000 terms: 0.2 s) | `test/regression/expr_int_ops.c` |
| `scanf("%s", &n)` and a `scanf` with a bad format and `&` arguments printed `internal error: ... not marked as address-taken` | the error paths evaluated `&n`, but scanf arguments are deliberately not boxed; `scanf_arg_type` types `&x` through `x` | `features/11_scanf/incorrect.c` |
| Constant float chains such as `((47.75f / 10.0f) / 10.0f) / 8.0f` differed from gcc in the last digit | constant folding in the semantic pass used double precision; each folded operation is now rounded to single precision | `features/18_float/correct.c` |
| `0.1f + 0.2f == 0.3f` was 0 in a constant expression but 1 in gcc | the float literals themselves were kept in double precision while folding; every float literal and every int-to-float conversion of a constant is now rounded to single precision | `features/18_float/correct.c` |
| Python traceback (`AttributeError`) on an unnamed `struct` or `enum` parameter (`int f(struct P)`) and on a function whose return type is an unknown struct | the semantic pass read `.name` of every type specifier, but struct and enum specifiers have a `tag`; the checks now look at the specifier kind first | `features/09_structs/incorrect_declarations.c`, `features/17_typedef_enum_const/incorrect.c` |
| Python traceback (`AttributeError`) for a string with a bad escape used as a `printf` format or `char` array initialiser (`"%d\\x"`) | after the escape error the literal had no byte value but the format and initialiser code read it; both stop when the literal already failed | `features/07_chars_strings/incorrect.c` |
| `&s` on a struct variable printed `internal error: ... was not marked as address-taken` after the real error | address-of on a struct now reports `unsupported feature: address of a struct` | `features/22_unsupported/incorrect_types.c` |
| Programs larger than SPIM's text or data segment ended in `Invalid address` or `Bad data address` | not a compiler bug but a simulator limit; the compiler now warns (section 5) | |

**Performance benchmarks** (SPIM runs about 2 million instructions per second):

| Program | Level | Compile (s) | Run on SPIM (s) |
| --- | --- | --- | --- |
| generated, 542 lines, 250 functions | -O0 | 0.45 | 0.02 |
| generated, 542 lines, 250 functions | -O2 | 2.55 | 0.01 |
| counting loop, 10 000 000 iterations | -O0 | 0.09 | 47.1 |
| counting loop, 10 000 000 iterations | -O2 | 0.09 | 25.4 |

Compile time at -O2 grows about with the square of the number of functions (inlining): 1.8 s for 200 functions, 15 s for 700.

## 7. Known limitations

- Dynamic memory: blocks are never split or merged; `new`/`delete` are not built. The allocator is C code added to programs that mention `malloc`, `calloc`, `realloc` or `free`, so their `--ast` and `--tac` output includes it.
- Pointers: no pointers to arrays or structs, no function pointers, a global pointer can only be initialised with `NULL` or a string, `p[i]` only (not `i[p]`). Address-taken scalars live in memory. The optimiser treats every store as possibly changing any load.
- Structs: no struct parameters or results, no `->`, no nested structs, no member initialisers inside the struct, tags are global.
- Lambdas: only `auto f = [..](..){..};` at block scope, called by name; no `[=]`, `[&]`, `mutable`, explicit return type or recursion.
- `-O2` inlining can make the static instruction count larger than at -O1 (it removes calls instead).
- Callee locals are not re-zeroed per inlined call (reading an uninitialised local is undefined in C anyway).
- Reference parameters (`int &r`) do not parse.

Possible extensions, none needed for the features above: `printf` widths and flags, a string library (`strlen`, `strcmp`), `rand`, caret diagnostics, warnings, references, user variadics.
