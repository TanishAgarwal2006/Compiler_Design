# Feature test index

Each language feature has its own folder in `test/features/`. A folder holds programs of three kinds; a feature that needs more than one file of a kind gets several, named after what each one covers (`correct_recursion.c`, `incorrect_calls.c`, ...).

| File | Purpose |
| --- | --- |
| `correct*.c` | typical, correct use of the feature; the output on SPIM must equal gcc's (g++ for lambdas) at -O0, -O1 and -O2 |
| `edge*.c` | the awkward cases: boundaries, wrap-around, empty bodies, evaluation order, interaction with other features |
| `incorrect*.c` | wrong programs, one file per kind of mistake; every line marked with a trailing `// expect: TEXT` comment must give exactly one error containing TEXT, and no other error may appear |

Next to a program, `NAME.expected` holds the gcc output, `NAME.in` the stdin and `NAME.args` the command-line arguments. A program prints a `[section]` heading before each group of checks, so a difference points at its feature at once. Programs that the grammar itself rejects (`22_unsupported/incorrect_syntax.c`) are checked against the syntax errors instead.

Run one program by hand (example: pointers), or write all its phase outputs into `logs/` (see [how_to_run.md](../how_to_run.md)):

```bash
bin/compiler test/features/08_pointers/edge.c -O2 -o /tmp/p.s && spim -quiet -file /tmp/p.s
bin/compiler test/features/08_pointers/incorrect_conversions.c    # prints every expected error, exit code 1
tools/make_logs.sh test/features/08_pointers/edge.c               # tokens, AST, TAC, assembly, output in logs/
```

![Test suite](../docs/diagrams/test-suite.svg)

| Suite | Covers | Programs (correct / edge / incorrect) | Rejected errors |
| --- | --- | --- | --- |
| [`01_arithmetic_bitwise`](features/01_arithmetic_bitwise) | `+ - * / %`, `& \| ^ ~ << >>`, precedence, literals (hex, octal, binary), char arithmetic, division and shift rules, 32-bit wrap-around | 1 / 1 / 3 | 11 |
| [`02_relational_logical`](features/02_relational_logical) | `< <= > >= == !=`, `&& \|\| !`, 0/1 results, short-circuit evaluation with side effects, chained comparisons, evaluation order | 1 / 2 / 1 | 5 |
| [`03_if_switch`](features/03_if_switch) | `if`/`else`, dangling else, `switch` with fall-through, `default`, nested switch, a command interpreter, `break`/`continue` inside | 2 / 1 / 1 | 7 |
| [`04_loops_goto`](features/04_loops_goto) | `for`, `while`, `do-while`, `until`, `do-until`, `break`, `continue`, `goto`, loop scope | 1 / 1 / 1 | 8 |
| [`05_arrays`](features/05_arrays) | one-dimensional `int`/`char`/`float` arrays, initialisers, indexing, arrays as arguments, global and static arrays | 1 / 1 / 2 | 14 |
| [`06_arrays_multidim`](features/06_arrays_multidim) | 2-D and 3-D arrays, nested and flat initialisers, row-major layout, rows passed to functions | 1 / 1 / 2 | 10 |
| [`07_chars_strings`](features/07_chars_strings) | `char`, string literals, escapes, `char*` parameters, `%c`/`%s`, `puts`, `putchar` | 1 / 1 / 1 | 8 |
| [`08_pointers`](features/08_pointers) | `&`, `*`, pointer arithmetic and comparison, `NULL`, multi-level pointers, pointer parameters and results, arrays of pointers, `void*` | 1 / 1 / 2 | 17 |
| [`09_structs`](features/09_structs) | `struct`, `typedef struct`, members, copy by assignment, arrays of structs, array members, global and static structs | 1 / 1 / 2 | 17 |
| [`10_printf`](features/10_printf) | `%d %i %c %s %f %%`, escapes, several arguments, rounding of floats | 1 / 1 / 2 | 10 |
| [`11_scanf`](features/11_scanf) | `scanf` of `%d %f %c %s`, return value, reading to the end of input in a loop, stdin files | 2 / 1 / 1 | 8 |
| [`12_functions_recursion`](features/12_functions_recursion) | parameters, results, conversions, many arguments (stack arguments), direct and mutual recursion, classic recursive algorithms, `main` rules | 2 / 2 / 4 | 19 |
| [`13_scope_static`](features/13_scope_static) | block scope, shadowing, globals, `static` locals/globals/functions, initialisers | 1 / 1 / 2 | 10 |
| [`14_dynamic_memory`](features/14_dynamic_memory) | `malloc`, `calloc`, `realloc`, `free`, reuse of freed blocks, heap arrays, matrices, growing stacks, index-linked lists | 2 / 1 / 1 | 4 |
| [`15_lambdas`](features/15_lambdas) | simple lambdas with by-value captures, shadowing, lambdas in loops, float lambdas, lambdas calling functions | 2 / 1 / 1 | 7 |
| [`16_command_line`](features/16_command_line) | `argc`, `argv`, `atoi`, a calculator over the arguments (arguments in `.args`) | 2 / 1 / 1 | 3 |
| [`17_typedef_enum_const`](features/17_typedef_enum_const) | `typedef` (scalar, array, struct, alias of alias), `enum` values, `const` | 1 / 1 / 1 | 6 |
| [`18_float`](features/18_float) | 32-bit float arithmetic, int/float mixing, casts, precision limits, `%f` rounding | 1 / 1 / 1 | 9 |
| [`19_ternary_compound_incdec_bool`](features/19_ternary_compound_incdec_bool) | `?:`, `+= -= *= /= %= &= \|= ^= <<= >>=`, `++`/`--`, `bool` | 1 / 1 / 1 | 8 |
| [`20_casts_sizeof_builtins`](features/20_casts_sizeof_builtins) | casts, `sizeof`, `abs`, `fabs`, `sqrt`, `putchar`, `getchar`, `puts`, `exit` | 1 / 1 / 1 | 6 |
| [`21_optimiser`](features/21_optimiser) | folding, propagation, dead code, CSE, LICM, inlining, tail calls, and what the optimiser must not change | 1 / 1 / 0 | none |
| [`22_unsupported`](features/22_unsupported) | classes, `new`/`delete`, variadic functions, function pointers, indirect calls, `union`, nested structs, struct parameters and results, pointers to structs, library calls that do not exist (`strlen`, `fopen`, `cin`), lambda capture by reference, syntax the grammar rejects (references, `template`, pointer to array) | 0 / 0 / 6 | 19 |

Total: 22 suites, 50 correct and edge programs, 37 incorrect programs, 206 rejected errors checked. Section headings in the correct and edge programs: 251.

Phase 1 and phase 2 programs (`test/lexer`, `test/parser`) are mapped in [COVERAGE.md](COVERAGE.md). The programs in `test/regression/` are older whole programs used by the unit tests and as extra checks of the optimiser and register allocator.
