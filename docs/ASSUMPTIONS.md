# Language rules followed and assumptions made

Part A lists the standard C rules the compiler follows and the feature suite (`test/features/`) that checks each one against gcc.
Part B lists every place where the compiler deliberately differs from C, or where C leaves the behaviour open and a choice had to be made.
The longer design discussion is in [DESIGN_DECISIONS.md](DESIGN_DECISIONS.md).

## A. Standard rules that are followed

| Rule | Behaviour | Test |
| --- | --- | --- |
| Integer division and `%` | truncate toward zero; `a % b` takes the sign of `a`; `(a/b)*b + a%b == a` | `01_arithmetic_bitwise` (edge) |
| Division or modulo by a constant zero | compile-time error (`division_by_zero`, `compound_div_zero`) | `01_arithmetic_bitwise` (incorrect) |
| Shifts | `>>` on `int` is arithmetic; `<<` wraps in 32 bits | `01_arithmetic_bitwise` |
| Operator precedence and associativity | as in C (`1 + 2 * 3`, `a > b > c`, `&` below `==`) | `01_arithmetic_bitwise`, `02_relational_logical` |
| `&&`, `\|\|` | short-circuit, result is 0 or 1; the right side is not evaluated when not needed | `02_relational_logical` |
| `!`, comparisons | result is `int` 0 or 1 | `02_relational_logical` |
| Usual arithmetic conversions | `char`→`int`, `int`→`float` when mixed; `float`→`int` by cast truncates toward zero | `20_casts_sizeof_builtins`, `01_arithmetic_bitwise` (edge) |
| `char` | 1 byte, signed; stores wrap modulo 256 (`char c = 200` is -56) | `01_arithmetic_bitwise` (edge) |
| `int` overflow | wraps in 32-bit two's complement (undefined in C, but this is what gcc does for the tested cases) | `01_arithmetic_bitwise` (edge) |
| `bool` | any non-zero value is stored as 1 | `19_ternary_compound_incdec_bool` |
| Arrays | row-major, zero-based; a partial initialiser fills the rest with 0; an array name used as a value is a pointer to element 0 | `05_arrays`, `06_arrays_multidim` |
| Pointer arithmetic | `p + n` scales by the element size; `p - q` gives the element count; pointers compare by address | `08_pointers` |
| `switch` | `case` labels must be distinct integer constants, fall-through works, `default` may be anywhere or absent | `03_if_switch` |
| `break`, `continue` | `break` leaves the nearest loop or `switch`; `continue` goes to the nearest loop (error inside a bare `switch`) | `04_loops_goto`, `03_if_switch` (incorrect) |
| `goto` | labels have function scope; a label must exist and be unique | `04_loops_goto` |
| Scope | block scope, an inner declaration hides an outer one, redeclaration in the same scope is an error | `13_scope_static` |
| `static` | a `static` local keeps its value between calls and is initialised once; `static` globals and functions are file-local | `13_scope_static` |
| Functions | argument count and types are checked, arguments are converted to the parameter type, `return` converts to the result type; `void` results cannot be used | `12_functions_recursion` |
| `main` | `int main(void)` or `int main(int argc, char *argv[])`; it must exist | `12_functions_recursion` (incorrect_no_main, incorrect_main_signature) |
| Lvalues | assignment, `++`, `--`, `&` need a modifiable lvalue; `const` objects and array names cannot be assigned | `17_typedef_enum_const`, `05_arrays`, `19_ternary_compound_incdec_bool` (incorrect) |
| Initialisers | global initialisers must be constants; too many initialisers is an error | `13_scope_static`, `05_arrays` (incorrect) |
| `printf` / `scanf` | the argument count and types are checked against the format; `scanf` arguments must be addresses | `10_printf`, `11_scanf` (incorrect) |
| `malloc` family | `malloc(n)` returns word-aligned memory; `calloc` zeroes it; `realloc` keeps the old contents; `free(NULL)` is allowed; freed blocks are reused | `14_dynamic_memory` |
| `sizeof` | evaluated at compile time; `sizeof(int)` 4, `sizeof(char)` 1, array size is element size times count | `20_casts_sizeof_builtins` |
| Name rules | every name is declared before use; the same name cannot be a variable and a function at one level | `13_scope_static` (incorrect) |

## B. Assumptions and deviations

1. **Language subset.** Only the features of [FEATURES.md](FEATURES.md) exist. Unsupported constructs (classes, `union`, function pointers, user variadic functions, references, struct parameters and results, `->`, pointers to arrays or structs) are rejected with an `unsupported feature` message (references, templates and pointers to arrays: a syntax error; file I/O and the string library: undeclared names), never accepted silently. Each kind has a test in `test/features/22_unsupported/`.
2. **`double` is 32 bits**, the same as `float`. An unsuffixed literal such as `0.1` is a float, whereas gcc computes it in double; a program mixing them can differ from gcc in the last printed digit. Use the `f` suffix to compare with gcc.
3. **Evaluation order of function arguments is left to right.** C leaves it unspecified (gcc happens to use right to left). No test depends on it, and neither should a program.
4. **Unspecified or undefined behaviour is not diagnosed.** Array bounds, use of a pointer after `free`, signed overflow and shifts by 32 or more are not checked; the generated code does whatever the machine does. Uninitialised locals read as 0 in the TAC interpreter, but a program must not rely on it.
5. **`printf` / `scanf` formats** must be string literals using `%d %i %c %f %s %%`; width, precision and flags are not supported. `printf` is a statement, not a value. `scanf` returns the number of conversions, or -1 at end of input; a mismatch such as letters for `%d` is not detected.
6. **Structures** are replaced by their members (scalar replacement) in the semantic pass, so they support members, arrays of structs, assignment, `typedef struct` and global or static structs only. `sizeof(struct S)` follows the usual C layout with alignment padding (`{char; int; char}` is 12 bytes).
7. **Lambdas** capture by value only, are called by name and cannot be passed or returned. They are lifted to ordinary functions.
8. **`sizeof(int *)` is 4**, because the target is a 32-bit MIPS. gcc on a 64-bit host prints 8, so tests avoid it.
9. **Reserved runtime names** (`read_int`, `print_int`, ...) cannot be redefined in a program.
10. **Optimisation preserves output.** `-O1` and `-O2` may remove dead code and reorder pure computation, but output and the return value of `main` are identical at all three levels; the tests check this for every valid program.
11. **SPIM limits.** SPIM 8.0 loads at most 16384 instructions (64 KB text), 64 KB of static data and a 256 KB stack, and the program cannot raise them. The compiler prints a warning on stderr when it comes close.
12. **Source encoding.** Source files are ASCII; `\xNN` and the usual escapes are accepted in strings and characters, an invalid hex escape is an error.
