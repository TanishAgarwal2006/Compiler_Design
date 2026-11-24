# How to run the compiler


## 1. Installation

| Tool | Version | Needed for |
| --- | --- | --- |
| Python | 3.10 or newer | the compiler |
| PLY | 3.11 | the lexer and parser (`pip install ply`) |
| SPIM | 8.0 | running the generated MIPS programs |
| gcc, g++ | any | only the tests (they create the expected output); not needed to compile or run programs |

```bash
pip install ply
sudo apt install spim gcc g++
```

SPIM is the MIPS simulator. The compiler's own job ends with the `.s` assembly file; SPIM only runs that file so you can see it works. Without SPIM every phase, including the assembly, still works.

## 2. Build

```bash
make          # creates bin/compiler, a small launcher for src/main.py
```

Without `make`, use `python3 src/main.py` wherever this guide says `bin/compiler`. `make clean` deletes everything that was generated (`bin/`, `out/`, `logs/`, caches).

## 3. Compile and run a program

```bash
bin/compiler prog.c -o prog.s       # C -> MIPS assembly (optimisation -O1 by default)
spim -quiet -file prog.s            # run it
```

SPIM prints a five-line banner before the program's own output. The exit status of `spim` is the value returned by `main`.

| Option | Meaning |
| --- | --- |
| `-O0` | no optimisation; every variable lives in a stack slot |
| `-O1` (default) | constant folding and propagation, dead-code removal, jump threading, register allocation |
| `-O2` | `-O1` plus common-subexpression elimination, loop-invariant code motion, inlining and tail calls turned into loops |
| `-o FILE.s` or `-S FILE.s` | write the MIPS assembly |
| `-o FILE.ir` | write the three-address code instead |

A first example you can run right now:

```bash
bin/compiler test/features/12_functions_recursion/correct_recursion.c -O2 -o /tmp/demo.s
spim -quiet -file /tmp/demo.s
```

If the source has an error the compiler prints each error with its line number, exits with status 1 and writes no output file. Run with no option at all, it only checks the program (through phase 3) and prints the errors or, for a correct program, its scopes and types:

```bash
bin/compiler test/features/04_loops_goto/incorrect.c
```

## 4. Run each phase

Each option below runs the compiler up to one phase and prints what that phase produced. Replace the file with any program.

| Phase | What it does | Command | You see |
| --- | --- | --- | --- |
| 1. Lexical analysis | source text into tokens | `bin/compiler prog.c --tokens` | a table of every token with its type |
| 2. Syntax analysis | tokens into a syntax tree | `bin/compiler prog.c --ast` | the abstract syntax tree |
| 2. Symbols | classifies every identifier | `bin/compiler prog.c --symbols` | variable, function, parameter and type names with their scopes |
| 3. Semantic analysis | types, scopes, checks | `bin/compiler prog.c --semantic` | scopes, types and frame layout, or the semantic errors |
| 3. Intermediate code | three-address code | `bin/compiler prog.c --tac` | the TAC, one instruction per line |
| 4. Optimisation | TAC after the optimiser | `bin/compiler prog.c --opt-tac -O2` | the optimised TAC |
| 4. Optimisation report | what the optimiser did | `bin/compiler prog.c --stats -O2` | counters and instruction counts per function |
| 4. Code generation | MIPS assembly | `bin/compiler prog.c -O2 -o prog.s` | the assembly file |
| all of 1 to 3 together | tokens, symbols, AST, semantic check | `bin/compiler prog.c --all` | all reports one after the other |

`--tokens`, `--symbols` and `--ast` can be combined. A phase stops the run if it finds an error, so a program with a syntax error never reaches phase 3.

Run the phases on one real program:

```bash
P=test/features/09_structs/correct.c
bin/compiler $P --tokens
bin/compiler $P --ast
bin/compiler $P --symbols
bin/compiler $P --semantic
bin/compiler $P --tac
bin/compiler $P --opt-tac -O2
bin/compiler $P --stats -O2
bin/compiler $P -O2 -o /tmp/structs.s && spim -quiet -file /tmp/structs.s
```

To see the three-address code run without any simulator (this is what the tests use as a reference):

```bash
bin/compiler $P -o /tmp/structs.ir
python3 src/phase3_intermediate_code/tac_interpreter.py /tmp/structs.ir
```

## 5. Special features

| Feature | How to run it | Example |
| --- | --- | --- |
| `scanf`, `getchar` (input) | give the input on standard input | `bin/compiler test/features/11_scanf/correct.c -o /tmp/s.s && spim -quiet -file /tmp/s.s < test/features/11_scanf/correct.in` |
| Read until end of input | same; the loop ends when `scanf` stops returning a conversion count | `test/features/11_scanf/correct_loop.c` with `correct_loop.in` |
| Command-line input (`argc`, `argv`, `atoi`) | put the arguments after the file name in the `spim` command | `spim -quiet -file /tmp/a.s 5 -3 12` (compile `test/features/16_command_line/correct_sum.c` first) |
| Lambdas | ordinary source: `auto f = [k](int x) { return x + k; };` (by-value captures, called by name) | `test/features/15_lambdas/correct_capture.c` |
| `until` and `do ... until` | extension keywords: the loop runs while the condition is false | `test/features/04_loops_goto/correct.c` |
| Dynamic memory | `malloc`, `calloc`, `realloc`, `free` work as in C | `test/features/14_dynamic_memory/correct_structures.c` |
| Pointers, multi-level pointers | `&x`, `*p`, `p[i]`, `p + n`, `int **pp` | `test/features/08_pointers/correct.c` |
| Structs, typedef, enum | members, assignment, arrays of structs | `test/features/09_structs/correct.c`, `test/features/17_typedef_enum_const/correct.c` |
| `static` locals and globals | keep their value between calls | `test/features/13_scope_static/correct.c` |
| `goto`, `break`, `continue` | labels inside a function | `test/features/04_loops_goto/edge.c` |
| Floats | `%f` prints exactly as C does | `test/features/18_float/correct.c` |
| Unsupported constructs (classes, `union`, function pointers, ...) | rejected with a message, never ignored | `bin/compiler test/features/22_unsupported/incorrect_types.c` |
| Optimiser at work | compare `-O0` and `-O2` | `bin/compiler test/features/21_optimiser/correct.c --stats -O0` and again with `-O2` |

The command-line arguments of the shipped tests are stored in a `.args` file next to each program, the input in a `.in` file; to run such a program by hand:

```bash
bin/compiler test/features/16_command_line/correct_sum.c -o /tmp/a.s
spim -quiet -file /tmp/a.s $(cat test/features/16_command_line/correct_sum.args)
```

## 6. Logs for every phase

One command writes what every phase produced for every test program, one folder per program:

```bash
make logs                                              # all programs in test/ (takes a few minutes)
tools/make_logs.sh test/features/09_structs/correct.c  # just one program (any .c file works)
tools/make_logs.sh a.c b.c                             # several
```

For a program `test/features/09_structs/correct.c` the folder `logs/features/09_structs/correct/` contains:

| File | Phase | Content |
| --- | --- | --- |
| `1_tokens.txt` | 1 | the token table |
| `2_symbols.txt` | 2 | identifiers with their scopes |
| `3_ast.txt` | 2 | the syntax tree |
| `4_semantic.txt` | 3 | scopes, types, frame layout |
| `5_tac.txt` | 3 | three-address code |
| `6_tac_optimized.txt` | 4 | TAC after the optimiser (-O2) |
| `7_optimizer_stats.txt` | 4 | what the optimiser did |
| `8_assembly.s` | 4 | the MIPS assembly (-O2) |
| `9_output.txt` | | the program's output when run on SPIM (uses the `.in` and `.args` files if present) |
| `errors.txt` | | only for a rejected program: the compiler's error messages |

A rejected program keeps the files of the phases before the one that failed, plus `errors.txt`; a program with a lexical or syntax error has only `errors.txt`. For example `logs/features/04_loops_goto/incorrect/` holds the token table, symbols and AST (the file parses) and the semantic errors in `errors.txt`. `logs/summary.txt` lists every program as `compiled` or `rejected`.

## 7. Tests

| Command | What it checks | Result now |
| --- | --- | --- |
| `make test` | every phase on every test program, plus the unit tests | 310 cases, 117 unit tests |
| `ALL_LEVELS=1 ./run.sh` | every program through SPIM at -O0, -O1 and -O2, compared with gcc; every incorrect program rejected with its expected messages | 400 checks |
| `bash test/runtime/run_runtime_tests.sh` | the MIPS runtime library (input readers, `atoi`, float printing) on SPIM | 18 harnesses |

Run only part of the tests:

```bash
python3 test/run_tests.py                         # the case checks and the unit tests (what `make test` runs)
python3 -m pytest -q test/unit/test_optimizer.py  # one unit test file (needs `pip install pytest`)
OPT=-O2 ./run.sh                                  # run.sh at one level only
```

Every feature has its own folder of programs, see [test/FEATURE_TESTS.md](test/FEATURE_TESTS.md): `correct*.c` (typical use), `edge*.c` (boundaries) and `incorrect*.c` (one file per kind of mistake, each wrong line marked `// expect: TEXT`). To run one feature, run its programs one by one:

```bash
for f in test/features/08_pointers/*.c; do echo "== $f"; bin/compiler $f -O2 -o /tmp/t.s 2>&1 | head -3; done
```

## 8. Requirements checklist

Relevant Testcases for each required feature (full matrix: [docs/FEATURES.md](docs/FEATURES.md)). Use the pattern `bin/compiler FILE -O2 -o /tmp/x.s && spim -quiet -file /tmp/x.s`, or `tools/make_logs.sh FILE` to get every phase.

| Requirement | Command To Run Relevant Files |
| --- | --- |
| Arithmetic, relational, logical, bitwise operators | `test/features/01_arithmetic_bitwise/correct.c`, `test/features/02_relational_logical/correct.c` |
| `if`/`else`, `switch` | `test/features/03_if_switch/correct.c` |
| `for`, `while`, `do-while`, `until` | `test/features/04_loops_goto/correct.c` |
| Arrays, multi-dimensional arrays | `test/features/05_arrays/correct.c`, `test/features/06_arrays_multidim/correct.c` |
| Pointers and multi-level pointers | `test/features/08_pointers/correct.c` |
| Structures | `test/features/09_structs/correct.c` |
| `printf`, `scanf` | `test/features/10_printf/correct.c`, `test/features/11_scanf/correct.c` with `correct.in` |
| Function calls with arguments, recursion | `test/features/12_functions_recursion/correct.c`, `correct_recursion.c` |
| `goto`, `break`, `continue` | `test/features/04_loops_goto/edge.c` |
| `static` | `test/features/13_scope_static/correct.c` |
| Dynamic memory | `test/features/14_dynamic_memory/correct.c` |
| Lambda | `test/features/15_lambdas/correct.c` |
| Command-line input | `test/features/16_command_line/correct.c` with `correct.args` |
| `typedef`, `enum` | `test/features/17_typedef_enum_const/correct.c` |
| Classes, variadic functions, function pointers, references, `union`, file I/O | rejected with a clear message: `bin/compiler test/features/22_unsupported/incorrect_*.c` |
| Lexical errors and syntax errors | `test/lexer/invalid/` and `test/parser/invalid/`, for example `for f in test/lexer/invalid/*.c; do bin/compiler $f; done` |
| Semantic errors | any `test/features/*/incorrect*.c` |
| Intermediate code | `--tac` (phase 3), `--opt-tac` (phase 4) |
| Optimisation and register allocation | `--stats -O0` against `--stats -O2`; `test/features/21_optimiser/` |
| MIPS code that runs | `-o prog.s` then `spim -quiet -file prog.s` |

## 9. If something does not run

| Message or symptom | Cause and fix |
| --- | --- |
| `bin/compiler: No such file or directory` | run `make` first |
| `ModuleNotFoundError: No module named 'ply'` | `pip install ply` |
| `spim: command not found` | `sudo apt install spim`; compiling and the other phases work without it |
| SPIM prints only its banner | the program printed nothing; check `main` and the input file |
| `spim: (parser) syntax error on line 1` | the `.s` file was not written (a compile error came first), or you ran SPIM on a `.c` or `.ir` file |
| a `scanf` program seems to wait forever | it is waiting for input: add `< file.in`, or press Ctrl-D |
| compile warning about SPIM limits | the program nears 16384 instructions, 64 KB data or 256 KB stack; see [docs/ASSUMPTIONS.md](docs/ASSUMPTIONS.md) |
