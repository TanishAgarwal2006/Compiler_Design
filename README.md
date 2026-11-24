# C-Subset Compiler to MIPS (SPIM)

A compiler for a documented subset of C, written in Python with PLY. It translates a `.c` file into MIPS assembly that runs on the SPIM 8.0 simulator, in four phases: lexical analysis, syntax analysis, semantic analysis with three-address code (TAC), and optimisation with MIPS code generation.

| | |
| --- | --- |
| Source language | a C subset: `int char float bool`, arrays, pointers, structs, functions, control flow, `printf`/`scanf`, `malloc`, simple lambdas ([feature matrix](docs/FEATURES.md)) |
| Intermediate representation | three-address code (quadruples), with an interpreter that serves as the test oracle ([how it is built](docs/TRANSLATION.md)) |
| Target | MIPS assembly for **SPIM 8.0** (`spim -quiet -file prog.s`) |
| Optimisation | `-O0`, `-O1` (default), `-O2`; Chaitin/Briggs graph-colouring register allocation |
| Implementation | Python 3.10+ with [PLY](https://www.dabeaz.com/ply/) (the only dependency) |
| Verification | 22 feature suites (correct, edge and incorrect programs), full unit test suite, and SPIM runtime harnesses |

**Contents:** [Quick start](#quick-start) · [Command-line reference](#command-line-reference) · [Project layout](#project-layout) · [The four phases](#the-four-phases) · [Language supported](#language-supported) · [Testing](#testing-and-verification) · [Assumptions and limits](#assumptions-and-limits) · [Documentation](#documentation)

## Quick start

Requirements:

| Tool | Version | Needed for |
| --- | --- | --- |
| Python | 3.10 or newer | the compiler |
| PLY | 3.11 | lexer and parser (`pip install ply`; the only Python package) |
| SPIM | 8.0 (`spim`) | running the generated MIPS programs |
| gcc | any | only the tests (expected output); not needed to compile or run programs |
| make | any | optional shortcuts |

```bash
pip install ply                # or `make setup` for a virtual environment
sudo apt install spim gcc      # simulator; gcc is only the test oracle
make                           # builds bin/compiler (a launcher for src/main.py)

bin/compiler prog.c -o prog.s  # C -> MIPS assembly, default -O1
spim -quiet -file prog.s       # run it (SPIM prints a 5-line banner first)
```

Without `make` the compiler runs as `python3 src/main.py prog.c -o prog.s`. A first complete run:

```bash
bin/compiler test/features/12_functions_recursion/correct.c -O2 -o /tmp/r.s
spim -quiet -file /tmp/r.s
```

The exit status of `spim` is the value returned by `main`.

## Command-line reference

```text
bin/compiler FILE.c [-O0|-O1|-O2] [-o OUT | -S OUT] [report options]
```

| Option | Meaning |
| --- | --- |
| (no option) | check the program through phase 3 and print the errors, or the scopes and types if it is correct |
| `-O0` | no optimisation, every variable in a stack slot |
| `-O1` (default) | constant folding and propagation, dead-code removal, jump threading, register allocation |
| `-O2` | `-O1` plus common-subexpression elimination, loop-invariant code motion, inlining, tail calls turned into loops |
| `-o x.s` or `-S x.s` | write MIPS assembly; `-o x.ir` writes the (unoptimised) TAC instead |
| `--tokens` | phase 1 report: the token stream |
| `--symbols` | phase 2 report: symbol classification of the parsed program |
| `--ast` | phase 2 report: the syntax tree |
| `--semantic` | phase 3 report: scopes, types, frame layout (or the semantic errors) |
| `--all` | tokens, symbols, AST and the semantic check together |
| `--tac`, `--opt-tac` | the TAC, and the TAC after optimisation |
| `--stats` | what the optimiser did, with static instruction counts per function |

`make logs` (or `tools/make_logs.sh prog.c` for one program) writes what every phase produced, one folder per program under `logs/`: the token table, symbols, AST, scopes and types, TAC, optimised TAC, optimiser statistics, the assembly and the output on SPIM. Details and the file list: [how_to_run.md](how_to_run.md).

A compile error is printed to stderr with its line number; the exit code is 1 and no output file is written.

### Features that need a special way to run

| Feature | How to run it |
| --- | --- |
| `scanf`, `getchar` (input) | give the input on stdin: `spim -quiet -file prog.s < input.txt` (example: `test/features/11_scanf/correct.c` with `correct.in`) |
| Command-line input (`argc`, `argv`, `atoi`) | put the arguments after the file name: `spim -quiet -file prog.s 10 20 30` (example: `test/features/16_command_line/correct.c` with `correct.args`) |
| Lambdas | ordinary source: `auto f = [k](int x) { return x + k; };`; the expected output of the tests comes from g++ |
| `until` and `do ... until` loops | extension keywords: they loop while the condition is false |
| Optimisation levels | `-O0`, `-O1`, `-O2`; every test passes at all three |
| TAC without a simulator | `bin/compiler prog.c -o prog.ir` then `python3 src/phase3_intermediate_code/tac_interpreter.py prog.ir [args] < input` |
| Size warnings | printed to stderr when a program nears SPIM's limits (see [ASSUMPTIONS.md](docs/ASSUMPTIONS.md)) |
| All phases at once | `make logs`, or `tools/make_logs.sh prog.c` for one program; files appear under `logs/` |
| Test suite | `python3 test/run_tests.py` (phase checks & unit tests), `./run.sh bin/compiler` (SPIM suite) |

## Project layout

```text
Compiler_Design/
├── src/
│   ├── main.py                          the only driver (all phases, all options)
│   ├── phase1_lexical_analysis/         PLY lexer                                   README.md
│   ├── phase2_syntax_analysis/          PLY grammar, AST, error recovery            README.md
│   ├── phase3_intermediate_code/        semantic analysis, TAC, TAC interpreter     README.md
│   ├── phase4_optimization_codegen/     optimiser, register allocator, MIPS, runtime   README.md
│   └── common/                          errors, literals, logging, C prelude (malloc), symbol report
├── test/
│   ├── features/                        22 feature suites: NN_name/{correct*.c, edge*.c, incorrect*.c}
│   ├── regression/                      older whole programs (optimiser targets, scanf loops, ...)
│   ├── lexer/  parser/                  phase 1 and 2 programs (valid/ and invalid/)
│   ├── unit/                            unit tests per subject
│   ├── runtime/                         assembly harnesses for the runtime library
│   ├── FEATURE_TESTS.md                 every feature suite with what it covers
│   └── COVERAGE.md                      how the tests are organised
├── tools/                               run_spim.py, mini_mips.py, make_runtime_test.py, make_logs.sh
├── docs/                                FEATURES, ASSUMPTIONS, DESIGN_DECISIONS, PROJECT_DESCRIPTION, GUIDE, ARCHITECTURE, TRANSLATION, REPORT, diagrams/
├── how_to_run.md                        every run command in detail (phases, special features, logs, tests)
├── makefile                             make, make test, make logs, make clean
└── run.sh                               runs every test program through SPIM
```

![Compiler architecture](docs/diagrams/compiler-architecture.svg)

The driver runs the phases in order and stops at the first phase that reports an error. Each phase folder has its own `README.md` with the design, the commands and the tests of that phase.

## The four phases

### Phase 1: Lexical analysis

Turns the source into tokens: keywords, identifiers, decimal/hex/octal/binary integers, floats, string and character literals with escapes, operators, comments and preprocessor lines. Nine kinds of lexical error (unterminated comment, string or character constant, illegal character, bad octal, malformed float, ...) are reported with the line number.

```bash
bin/compiler test/features/01_arithmetic_bitwise/correct.c --tokens
```

Details: [src/phase1_lexical_analysis/README.md](src/phase1_lexical_analysis/README.md).

### Phase 2: Syntax analysis

A PLY LALR grammar for the C subset builds the AST. Syntax errors use panic-mode recovery (skip to the next `;`, then resume), so one mistake is reported once and parsing continues. `typedef` names are fed back from the parser to the lexer so they can be used as types.

```bash
bin/compiler test/features/09_structs/correct.c --ast
bin/compiler test/features/09_structs/correct.c --symbols
```

Details: [src/phase2_syntax_analysis/README.md](src/phase2_syntax_analysis/README.md).

### Phase 3: Semantic analysis and intermediate code

The semantic pass builds scopes and types, applies the C conversions, folds constants and checks the program (more than 100 distinct errors). It lifts lambdas to functions and replaces structs by their members. The generator then writes three-address code; the TAC interpreter runs it and is the oracle for everything after this phase.

```bash
bin/compiler prog.c --semantic        # scopes, types, frame layout
bin/compiler prog.c --tac             # unoptimised TAC
```

Details: [src/phase3_intermediate_code/README.md](src/phase3_intermediate_code/README.md), [docs/TRANSLATION.md](docs/TRANSLATION.md).

### Phase 4: Optimisation and MIPS generation

Optimiser (folding, propagation, dead-code removal, jump threading, CSE, loop-invariant code motion, inlining, tail calls), Chaitin/Briggs register allocation, instruction selection for SPIM and a runtime library written in MIPS (`scanf` readers, `atoi`, exact C `%f` printing).

```bash
bin/compiler prog.c -O2 -o prog.s
bin/compiler prog.c --stats -O2       # what the optimiser did
bin/compiler prog.c --opt-tac -O2     # the optimised TAC
```

Details: [src/phase4_optimization_codegen/README.md](src/phase4_optimization_codegen/README.md).

## Language supported

![Feature map](docs/diagrams/feature-map.svg)

**Basic:** arithmetic, relational, logical and bitwise operators; `if/else`; `for`, `while`, `do-while`; `switch`; arrays (`int`, `char`, `float`, multi-dimensional); pointers (`&x`, `*p`, `p[i]`, `p + n`, `p - q`, comparisons, `NULL`, `void *`, casts between pointer types, pointer parameters and results, arrays of pointers); structures; `printf` and `scanf` (including loops that read to end of input); functions with arguments; `goto`, `break`, `continue`; `static` globals, functions and locals.

**Advanced:** recursion (direct and mutual); dynamic memory (`malloc`, `calloc`, `realloc`, `free`); simple lambdas with by-value captures; command-line input (`argc`, `argv`, `atoi`); `typedef`; `enum`; `until` and `do-until`; multi-level pointers (`int **pp`); multi-dimensional arrays.

**Added beyond the list:** `bool`, `const`, ternary `?:`, compound assignment, `++` and `--`, casts, `sizeof`; the built-ins `putchar getchar puts exit abs sqrt fabs`; passing one row of a 2-D array to a function; three optimisation levels; an own `scanf` runtime (SPIM's `read_int` eats a whole line) and exact C `%f` printing.

**Rejected with a clear `unsupported feature` message:** classes, `new`/`delete`, function pointers, user-defined variadic functions, `union`, nested structs, struct parameters and results, `->`, pointers to structs, lambda capture by reference. **Rejected by the grammar (syntax error):** references (`int &r`), templates, pointers to arrays. **Not provided (undeclared name):** file I/O and streams (`fopen`, `cin`), the string library (`strlen`). Each of these has a test in `test/features/22_unsupported/`.

The feature-by-feature matrix, one row per feature and phase, is [docs/FEATURES.md](docs/FEATURES.md).

## Testing and verification

Every feature has its own folder in `test/features/` with programs of three kinds (more than one of a kind where a feature needs it):

| Program | Purpose |
| --- | --- |
| `correct*.c` | typical use; the output on SPIM must equal gcc's at -O0, -O1 and -O2 |
| `edge*.c` | boundaries and awkward cases: wrap-around, empty bodies, evaluation order, interaction with other features |
| `incorrect*.c` | wrong code, one file per kind of mistake; each line marked `// expect: TEXT` must produce exactly one error containing TEXT, and no other error may appear |

Programs print a `[section]` heading before each group of checks. The expected output is generated by gcc (g++ for lambdas) and stored in `.expected`; it is never typed by hand. The suites and what each covers are listed in [test/FEATURE_TESTS.md](test/FEATURE_TESTS.md).

![Test suite](docs/diagrams/test-suite.svg)

```bash
make test                      # phase 1-4 checks on every program, plus the unit tests
ALL_LEVELS=1 ./run.sh          # every program through SPIM at -O0, -O1 and -O2
bash test/runtime/run_runtime_tests.sh   # the MIPS runtime library on SPIM
```

| What | Result |
| --- | --- |
| `make test` | 310 cases and 117 unit tests, all passing |
| `ALL_LEVELS=1 ./run.sh` | 400 checks passing: 121 correct and edge programs at -O0, -O1 and -O2 equal the gcc output on SPIM; 37 incorrect programs are rejected with all 206 expected errors |
| `bash test/runtime/run_runtime_tests.sh` | 18 runtime harnesses on SPIM (includes 328 float values against Python's `%f`) |

## Assumptions and limits

The compiler follows standard C for every supported feature (integer division and shifts, short-circuit evaluation, conversions, pointer arithmetic, scoping, `switch` fall-through, and so on). [docs/ASSUMPTIONS.md](docs/ASSUMPTIONS.md) lists those rules with the test that checks each one, and, separately, every assumption and deviation. The main ones:

- `double` is 32 bits (the same as `float`); use the `f` suffix on float literals when comparing with gcc.
- Function arguments are evaluated left to right (C leaves the order unspecified).
- `printf`/`scanf` formats use `%d %i %c %f %s %%` only (no width or precision); `printf` is not a value.
- Array bounds, overflow of shifts and use after `free` are not diagnosed (undefined behaviour in C too); signed overflow wraps.
- SPIM's default limits apply to the generated program (16384 instructions, 64 KB static data, 256 KB stack); the compiler warns when a program comes close.

## Documentation

| File | Content |
| --- | --- |
| [how_to_run.md](how_to_run.md) | every command: each phase, special features, logs, tests, requirements checklist |
| [docs/FEATURES.md](docs/FEATURES.md) | feature matrix: what works in each phase, with the test suite of each feature |
| [test/FEATURE_TESTS.md](test/FEATURE_TESTS.md) | the 22 feature suites: correct, edge and incorrect programs |
| [docs/ASSUMPTIONS.md](docs/ASSUMPTIONS.md) | C rules followed, and every assumption or deviation |
| [docs/DESIGN_DECISIONS.md](docs/DESIGN_DECISIONS.md) | why the compiler is built the way it is (IR, register allocation, runtime) |
| [docs/PROJECT_DESCRIPTION.md](docs/PROJECT_DESCRIPTION.md) | the language, verification results, bugs found, limits |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), [docs/TRANSLATION.md](docs/TRANSLATION.md) | module overview; how each construct is translated to TAC and MIPS |
| [docs/GUIDE.md](docs/GUIDE.md) | set-up, verification, adding a feature, troubleshooting |
| [docs/REPORT.md](docs/REPORT.md) | project report following the four phases |
