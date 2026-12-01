# Test coverage map

How the tests are organised, from the lexer to the generated code.

| Part | Where | What it checks |
| --- | --- | --- |
| Phase 1, lexer | `test/lexer/valid`, `test/lexer/invalid` | every token kind and every lexical error (tables below) |
| Phase 2, parser | `test/parser/valid`, `test/parser/invalid` | every grammar rule and syntax-error recovery (tables below) |
| Phases 3 and 4, feature suites | `test/features/NN_name/` | **correct**, **edge** and **incorrect** programs per language feature, see [FEATURE_TESTS.md](FEATURE_TESTS.md) |
| Regression programs | `test/regression/` | older whole programs aimed at optimiser, register allocator, scanf loops, argv, builtins; also used by the unit tests |
| Unit tests | `test/unit/` | IR, semantic analysis, optimiser, register allocation, code generation, runtime helpers |
| Runtime harnesses | `test/runtime/` | the MIPS runtime library on SPIM (`scanf` readers, `atoi`, `%f` printing, `malloc`) |

## Phase 1 — Lexical (`test/lexer/`)

### valid/

| Feature | File |
| --- | --- |
| Reserved keywords (`if`, `else`, `for`, `while`, `do`, `break`, `continue`, `goto`, `typedef`, `return`, `printf`, `scanf`, type names) | `valid/general_tokens.c` |
| Delimiters (`{} () [] ; , :`) | `valid/general_tokens.c` |
| Arithmetic operators (`+ - * / %`) | `valid/general_tokens.c` |
| Compound assignment (`+= -= *= /= %=`) | `valid/general_tokens.c` |
| Increment/decrement (`++ --`, prefix and postfix) | `valid/general_tokens.c` |
| Relational operators (`== != < <= > >=`) | `valid/general_tokens.c` |
| Logical operators (`&& \|\| !`) | `valid/general_tokens.c` |
| Decimal integer literals | `valid/numeric_literals.c` |
| Hexadecimal literals (`0x2A`) | `valid/numeric_literals.c` |
| Octal literals (`052`) | `valid/numeric_literals.c` |
| Binary literals (`0b101010`) | `valid/numeric_literals.c` |
| String literals | `valid/string_and_char_literals.c` |
| Char literals + escape sequences (`\n \t \'`) | `valid/string_and_char_literals.c` |
| Line comments (`//`) | `valid/comments_and_preprocessor.c` |
| Block comments (`/* */`, multi-line) | `valid/comments_and_preprocessor.c` |
| Preprocessor directives (`#include`, `#define`) | `valid/comments_and_preprocessor.c` |
| Float literals (plain, exponent, leading-dot, `f` suffix) | `valid/comments_and_preprocessor.c` |

### invalid/

| Error category | File |
| --- | --- |
| Illegal character (`@`) | `invalid/illegal_character.c` |
| Unterminated string literal | `invalid/unterminated_string.c` |
| Unterminated char literal | `invalid/unterminated_char.c` |
| Invalid octal literal (bad digit) | `invalid/invalid_octal_literal.c` |
| Multi-character constant (`'AB'`) | `invalid/multi_character_constant.c` |
| Empty character constant (`''`) | `invalid/empty_character_constant.c` |
| Unterminated block comment | `invalid/unterminated_block_comment.c` |
| Malformed float (two decimal points) | `invalid/malformed_float.c` |
| Unknown preprocessor directive (`#includ`) | `invalid/unknown_directive.c` |

These 9 stayed one-file-per-category rather than being merged: each is
already a single, minimal, distinct lexical error, and merging any of them
would put more than one deliberate error in one file — which is exactly
what the invalid-file design rule (one unambiguous cause of failure per
file) rules out.

## Phase 2 — Syntax (`test/parser/`)

### valid/

| Feature | File |
| --- | --- |
| Arithmetic/relational/logical operators | `valid/expressions_and_operators.c` |
| Unary operators (`- + --`) | `valid/expressions_and_operators.c` |
| Operator precedence & associativity (incl. right-assoc chained `=`) | `valid/expressions_and_operators.c` |
| Compound assignment precedence | `valid/expressions_and_operators.c` |
| `if`/`else if`/`else` | `valid/control_flow.c` |
| Dangling-else attachment | `valid/control_flow.c` |
| `for` (incl. `for (;;)` and a declaration in the init slot, `for (int i = 0; ...)`) | `valid/control_flow.c` |
| `while` (incl. empty body, `;`-only body) | `valid/control_flow.c` |
| `do`-`while` | `valid/control_flow.c` |
| `switch`/`case`/`default` (incl. fall-through case labels and an empty `switch (x) { }` body) | `valid/control_flow.c` |
| `break` / `continue` | `valid/control_flow.c` |
| `goto` and labels | `valid/control_flow.c` |
| Integer arrays | `valid/arrays_and_pointers.c` |
| Char arrays (incl. string-initialized array) | `valid/arrays_and_pointers.c` |
| Multidimensional arrays (2D and 3D) | `valid/arrays_and_pointers.c` |
| Complex indexing (expressions and function calls as indices) | `valid/arrays_and_pointers.c` |
| `argc`/`argv`-style parameters (`int argc, char *argv[]`) | `valid/arrays_and_pointers.c` |
| Pointers, address-of / dereference (`& *`) | `valid/arrays_and_pointers.c` |
| Multi-level pointers (`**pp`) | `valid/arrays_and_pointers.c` |
| `struct` definition and member access (`.`) | `valid/structs_unions_enums.c` |
| Pointer-to-struct member access (`->`) | `valid/structs_unions_enums.c` |
| `enum` (implicit values, explicit values) | `valid/structs_unions_enums.c` |
| `union` | `valid/structs_unions_enums.c` |
| `typedef` | `valid/structs_unions_enums.c` |
| Function calls with arguments | `valid/functions_and_recursion.c` |
| Recursive function calls | `valid/functions_and_recursion.c` |
| Function pointers (declaration, assignment, call through) | `valid/functions_and_recursion.c` |
| Empty `(void)` parameter list | `valid/functions_and_recursion.c` |
| Unnamed (abstract) parameters (`int f(int, int);`) | `valid/functions_and_recursion.c` |
| `printf`/`scanf` with multiple arguments | `valid/io_and_input.c` |
| Reading a variable-length series of values (command-line-style input) | `valid/io_and_input.c` |
| `float` / `double` | `valid/types_and_qualifiers.c` |
| Integer size/sign modifiers (`unsigned long`, `signed char`, `short`) | `valid/types_and_qualifiers.c` |
| `const` | `valid/types_and_qualifiers.c` |
| `static` / `extern` | `valid/types_and_qualifiers.c`, `valid/static_locals.c` |
| `bool` normalised to 0/1 | `valid/bool_normalise.c`, `unit/test_features.py` |
| `scanf` value, EOF loops | `valid/scanf_eof_loop.c`, `valid/scanf_pairs.c`, `unit/test_features.py` |
| `bool` / `true` / `false` | `valid/types_and_qualifiers.c` |
| `class` definition and member functions | `valid/classes.c` |
| Inheritance (`class Dog : public Animal`) | `valid/classes.c` |
| `public` / `private` / `protected` access labels | `valid/classes.c` |
| Multiple declarators sharing one type (`int a, b = 5, arr[10];`) | `valid/declarations_and_blocks.c` |
| Empty statements (`;`) | `valid/declarations_and_blocks.c` |
| Nested compound blocks | `valid/declarations_and_blocks.c` |
| Bitwise operators (`\| ^ ~ << >>`) and compound-assignment forms | `valid/bitwise_ternary_and_variadic.c` |
| Ternary operator (`?:`), including nesting | `valid/bitwise_ternary_and_variadic.c` |
| `until` / `do`-`until` loops | `valid/bitwise_ternary_and_variadic.c` |
| Variadic parameters (`...`) | `valid/bitwise_ternary_and_variadic.c` |
| `new` (plain, array form `new T[n]`, constructor-args form `new T(args)`) | `valid/new_delete_and_scope.c` |
| `delete` / `delete[]` | `valid/new_delete_and_scope.c` |
| Scope resolution (`::`) for a base-class/static member | `valid/new_delete_and_scope.c` |

### invalid/

| Error category | File |
| --- | --- |
| Missing semicolon | `invalid/missing_semicolon.c` |
| Unbalanced parentheses | `invalid/unbalanced_parentheses.c` |
| Missing closing brace | `invalid/missing_brace.c` |
| `if` condition missing parentheses | `invalid/missing_condition_parens.c` |
| Function call missing argument separator | `invalid/bad_function_call_syntax.c` |
| `case` label missing its colon | `invalid/bad_switch_case.c` |
| `delete[` missing its closing bracket | `invalid/bad_delete_syntax.c` |

Error reporting uses panic-mode recovery (`error SEMI` at both statement and
top-level scope, per the standard yacc/PLY pattern - see `p_statement_error`
/ `p_external_declaration_error` in `parser.py`): after a syntax error, the
parser discards tokens up to the next `;` and resumes there, rather than
re-reporting an error for every token until EOF. Each file above now
reports one error per genuine problem instead of a cascade.

## Not covered because not implemented

Reference declarators (`int &r = x;`) and file manipulation (`fopen`, `fread`, ...) have no grammar rules and no tests. Every other construct accepted by the grammar has at least one test, and the shift/reduce count of the grammar is 1 (the cast rule).


## Phases 3 and 4

A program in `test/features/*/correct*.c` or `edge*.c` is compiled at `-O0`, `-O1` and `-O2`, run on SPIM and compared with the output of gcc (g++ for lambdas), saved in the `.expected` file next to it. `NAME.in` and `NAME.args` give stdin and command-line arguments where a feature needs them.
A program in `test/features/*/incorrect*.c` must be rejected by the compiler: every line that carries a trailing `// expect: TEXT` comment must produce one error containing TEXT, and no other error may appear. A file `incorrect_NAME.c` holds a case that cannot share a file with others (no `main`, or an error that is only found when generating code).

Optimiser, register allocator and built-ins:

| Check | Test files |
| --- | --- |
| Folding, propagation, algebraic identities, strength reduction | `regression/opt_constants`, `unit/test_optimizer` |
| CSE and loop-invariant code motion | `regression/opt_cse_licm`, `unit/test_optimizer` |
| Register allocation: colouring, spills, callee-saved registers across calls | `regression/opt_pressure`, `unit/test_regalloc` |
| Inlining and self tail calls (-O2) | `regression/opt_inline_tail`, `unit/test_inline_tail` |
| Constant branches, unreachable code, jump threading | `regression/opt_branches`, `unit/test_optimizer` |
| Built-ins `putchar getchar puts exit abs sqrt fabs` | `features/20_casts_sizeof_builtins`, `regression/builtins_io`, `unit/test_builtins` |
| Every program gives the same output at -O0, -O1 and -O2 | `run.sh` with `ALL_LEVELS=1`, `unit/test_optimizer` |
