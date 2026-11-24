# Feature matrix

One row per feature of the assignment list. A cell is **Y** (works), **-** (not supported, rejected cleanly) or **part**.
"Tests" names the feature suite in `test/features/` (a folder with `correct*.c`, `edge*.c` and `incorrect*.c` programs, see [../test/FEATURE_TESTS.md](../test/FEATURE_TESTS.md)). Every **Y** below was run on SPIM at -O0, -O1 and -O2 ([PROJECT_DESCRIPTION.md](PROJECT_DESCRIPTION.md) lists what is not built and the deviations from C).

![Feature map](diagrams/feature-map.svg)

| Phase | Fully working | Partial | Not supported |
| --- | :-: | :-: | :-: |
| Lexer | 28 | 0 | 0 |
| Parser | 26 | 1 | 1 |
| Semantic, TAC, MIPS | 22 | 0 | 6 |

Legend: **Y** works, **part** works with documented gaps, **-** rejected with `unsupported feature` or not parsed.

## Basic features

| Feature | Lex | Parse | Semantic | TAC | MIPS | Tests |
| --- | :-: | :-: | :-: | :-: | :-: | --- |
| Arithmetic, relational, logical, bitwise operators | Y | Y | Y | Y | Y | `01_arithmetic_bitwise`, `02_relational_logical` |
| if / else | Y | Y | Y | Y | Y | `03_if_switch` |
| for, while, do-while | Y | Y | Y | Y | Y | `04_loops_goto` |
| switch | Y | Y | Y | Y | Y | `03_if_switch` |
| Arrays: int, char, float, multi-dimensional | Y | Y | Y | Y | Y | `05_arrays`, `06_arrays_multidim` |
| Pointers (`&x`, `*p`, `p[i]`, `p + n`, `p - q`, `++`, comparisons, `NULL`, `void *`, casts between pointer types, pointer params/results, arrays of pointers; no pointers to arrays/structs) | Y | Y | Y | Y | Y | `08_pointers` |
| Structure (scalar replacement: members, `typedef struct`, struct arrays, struct assignment, global/static; no struct parameters, no `->`) | Y | Y | Y | Y | Y | `09_structs` |
| printf, scanf | Y | Y | Y | Y | Y | `10_printf`, `11_scanf` |
| scanf value / EOF loops | Y | Y | Y | Y | Y | `11_scanf` |
| Function call with arguments | Y | Y | Y | Y | Y | `12_functions_recursion` |
| goto, break, continue | Y | Y | Y | Y | Y | `04_loops_goto` |
| static (globals, functions) | Y | Y | Y | Y | Y | `13_scope_static` |
| static (locals) | Y | Y | Y | Y | Y | `13_scope_static` |

## Advanced features

| Feature | Lex | Parse | Semantic | TAC | MIPS | Tests |
| --- | :-: | :-: | :-: | :-: | :-: | --- |
| Recursive calls | Y | Y | Y | Y | Y | `12_functions_recursion` |
| Class and object, inheritance, public/private/protected | Y | Y | - | - | - | `22_unsupported` |
| Variable-argument functions (user defined) | Y | Y | - | - | - | `22_unsupported` |
| Dynamic memory (`malloc`, `calloc`, `realloc`, `free` from a C prelude on SPIM `sbrk`, first-fit free list; `new`/`delete` are rejected) | Y | Y | Y | Y | Y | `14_dynamic_memory` |
| Lambda (simple: by-value captures, called by name) | Y | Y | Y | Y | Y | `15_lambdas` |
| Function pointer | Y | Y | - | - | - | `22_unsupported` |
| Command-line input (`argc`, `argv`, `atoi`) | Y | Y | Y | Y | Y | `16_command_line` |
| typedef | Y | Y | Y | Y | Y | `17_typedef_enum_const` |
| Reference (`int &r`) | Y | - | - | - | - | `22_unsupported` (syntax error) |
| enum | Y | Y | Y | Y | Y | `17_typedef_enum_const` |
| union | Y | Y | - | - | - | `09_structs` (rejected) |
| File manipulation | Y | part (plain calls) | - | - | - | `22_unsupported` (undeclared `fopen`) |
| until / do-until | Y | Y | Y | Y | Y | `04_loops_goto` |
| Multi-level pointers (`int **pp`, `int ***`, `*pp = &x`, arrays of pointers) | Y | Y | Y | Y | Y | `08_pointers` |
| Multi-dimensional arrays | Y | Y | Y | Y | Y | `06_arrays_multidim` |

## Extras beyond the list

| Extra | Tests |
| --- | --- |
| `bool`, `true`, `false` (normalised to 0 or 1), ternary `?:`, compound assignment, `++` and `--` | `19_ternary_compound_incdec_bool` |
| casts, `sizeof`, built-ins `putchar getchar puts exit abs sqrt fabs` | `20_casts_sizeof_builtins` |
| `float` arithmetic with exact C `%f` printing | `18_float` |
| `const`, `enum`, `typedef` | `17_typedef_enum_const` |
| `-O0`, `-O1`, `-O2` with graph-colouring register allocation, inlining, tail calls | `21_optimiser`, `test/unit/test_optimizer.py`, `test/unit/test_regalloc.py`, `test/unit/test_inline_tail.py` |
| constructs outside the subset are rejected with a clear message | `22_unsupported` |

The feature suites are in `test/features/`; the programs of `test/regression/` are the older regression programs (optimiser and register-allocator targets, scanf loops, argv and others) that the unit tests also use.
