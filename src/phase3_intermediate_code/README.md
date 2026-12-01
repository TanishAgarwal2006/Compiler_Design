# Phase 3: Semantic Analysis and Three-Address Code

Pipeline: AST -> `semantic_analyzer.py` (annotated AST + symbol table) -> `ir_generator.py` (TAC objects) ->
`tac.py` formatter (IR text file) -> `tac_interpreter.py` (checks and runs the IR).

```bash
python3 src/main.py FILE.c --semantic      # scoped symbol table, or the errors (exit code 1)
python3 src/main.py FILE.c --tac           # the TAC
python3 src/main.py FILE.c -o FILE.ir      # write the TAC file
python3 src/phase3_intermediate_code/tac_interpreter.py FILE.ir [args] < input     # run a TAC file
```

## Design decisions

| Design choice | Why it fits this compiler |
| --- | --- |
| Quadruples `(op, arg1, arg2, result)` | Simple to print, test, optimise and lower to MIPS; temporaries are explicit. |
| Explicit labels and jumps; conditions compiled with inherited true/false labels | `if`, loops, `break`, `continue`, `goto`, `&&`, `||` and `!` reduce to labels and jumps without backpatching or extra temporaries. |
| Per-function symbol scopes with unique IR names (`x`, `x.1`) | The IR needs storage and type information for locals, parameters, globals and arrays; shadowed names become distinct. |
| Row-major byte offsets | `a[i][j]` becomes one `load`/`store` with offset `i*stride0 + j*stride1`; constant indices fold into one constant. |
| `param`, `call`, `return` instructions | Argument passing and results are visible in the IR and give a clear base for recursive MIPS calls. |
| A TAC interpreter next to the generator | It is the executable specification of the IR and the oracle for the optimiser and the back end (output equals gcc). |

## Modules

| Module | Role |
| --- | --- |
| `type_system.py` | `int`, `char`, `float`, `void`, pointers, arrays, struct and function types, compared structurally (named so it does not shadow Python's `types`) |
| `symbol_table.py` | nested scopes, unique IR names, size and offset per symbol, frame size per function |
| `semantic_analyzer.py` | `analyze(program)`: declarations, types, conversions, constant folding, all `semantic error at line N: ...` messages; annotates the AST (`ctype`, `const_value`, `symbol`, `init_elems`, `format_items`, ...; list in the module docstring); lifts lambdas and replaces structs |
| `ir_generator.py` | one `visit_<NodeKind>` per AST node; produces the `IRModule` |
| `tac.py` | `Instr` quadruples, IR module classes, temp and label generators, text formatter |
| `tac_interpreter.py` | loads, checks and runs IR text (see "IR semantics") |
| `src/common/literals.py` | unescaping of character and string literals |

## Accepted and rejected input

- Types: `int`, `char`, `float`, `bool` (stored as 0 or 1), `void`; `double` is an alias of `float`, `short`, `long`, `signed` and `unsigned` of `int`. `const` variables with a constant initialiser can be array sizes.
- `main` may be `main()`, `main(void)` or `main(int argc, char *argv[])`, returning `int` or `void`.
- `printf` and `scanf` formats must be string literals using only `%d %i %c %f %s %%`; widths, precision and length modifiers are rejected with a clear message. `printf` cannot be used as a value.
- Names must be declared before use (prototypes are accepted). `static` is accepted on globals, functions and locals; a static local becomes a data-area variable named `<function>__<name>` with a constant initialiser.
- Pointers, structs, lambdas, rows and `malloc` are described under "How the features are lowered". Everything outside the subset is rejected with `unsupported feature: ...`.

## IR file layout

```text
.data
str0: "sum = "                 string literal (C-style escapes)
global g : int = 5             scalar global, optional constant initial value
.text
func fact(int n) : int         params with types; return type int|char|float|str|void
    local int y                scalar local
    local int a[3][4]          array local (dimensions after the name)
    temp t1:int, t2:float      every temp with its type (8 per line)
    if n > 1 goto L1
    ...
endfunc
```

Types are `int`, `char`, `float` and `str` (a `char *` string handle: a 4-byte
address). Array parameters are written `int a[]` or `int m[][3]`; `argv` is
`str argv[]`. Labels are at column 0, every instruction is indented four spaces,
and a blank line separates functions.

Instruction forms: `x = y`, `x = y op z`, `x = - y` (also `~ ! -f i2f f2i i2c`),
`goto L`, `if x relop y goto L`, `L:`, `x = a[off]`, `a[off] = y`, `param x`,
`x = call f, n`, `call f, n`, `return`, `return y`. Operators are
`+ - * / % & | ^ << >> == != < <= > >=` and the float forms `+f -f *f /f ==f !=f <f <=f >f >=f`.

In the Python objects a jump or label stores its target in `result`, a conditional
jump has the opcode `if<`, `if==f`, ... and `store` is `result[arg2] = arg1`.

## IR design notes

- `str` is an IR type for string handles (a `char *` parameter or variable is a `str` slot, `argv` is an array of `str`).
- Dimensions are written after the name in `local` lines and parameters, and after the type in `global` lines.
- Every `printf` piece is its own `param`/`call print_*` pair; literal text always goes through `print_str`. All arguments are evaluated before the first piece is printed, as in C.
- A function whose last instruction is not a `return` gets an implicit one (`return`, or `return 0` / `return 0.0`), so no function falls off its end.
- Temp names skip any name a variable already uses, and string labels (`str0`, `str1`, ...) skip variable names too. The interpreter recognises instructions by shape, so variables called `param`, `call`, `inf` etc. also work.
- Infinity in a float constant is written `1e999`.

## IR semantics (what the interpreter implements)

- `int`: 32-bit two's complement with wrap-around; `/` truncates toward zero, `%` takes the sign of the dividend; shifts use the low 5 bits of the count and `>>` is arithmetic.
- `char`: signed 8-bit. `i2c` keeps the low 8 bits and sign-extends. Loads from char arrays sign-extend, stores truncate.
- `float`: IEEE single precision; every result is rounded through a 32-bit pack. `f2i` truncates toward zero (out-of-range gives the minimum int, as on x86). `print_float` prints like C's `%f`.
- Memory: flat bytes. Arrays and strings live there; an array name is its base address, a `str` slot holds an address. Scalars are named slots. Uninitialised locals read as 0.
- `param` pushes on a pending list; `call f, n` takes the last `n`. `argv` strings and the pointer array are placed in memory before `main` runs.
- Intrinsics: `print_int print_char print_str print_float read_int read_char read_float read_str atoi at_eof exit sqrt fabs`. `at_eof` skips white space and returns 1 if only EOF is left (used by `scanf` when its value is used).
- Loading checks the IR: undefined names and labels, duplicate declarations, wrong parameter counts or types, `int`/`float`/address mix-ups. Running reports division by zero, bad addresses, runaway loops (`--max-steps=N`, default 50 million) and runaway recursion.
- Exit status: `main`'s return value (low 8 bits); 125 for an IR or runtime error.

## Contract with phase 4

Everything phase 4 needs is in the `.ir` file (or the `IRModule` returned by `generate(ast, result)`; `tac.format_module` prints it, `tac_interpreter.parse_ir` reads the text back). The interpreter is the executable specification: when in doubt about what an instruction means, run it there.

- One `.data` section: string labels (`strN: "..."`, NUL added by the consumer) and globals. A global scalar has an optional constant initialiser. A global array initialiser is the flattened row-major element list with trailing zeros dropped (the rest is zero). `char g[] = "hi"` is a `char` array whose list holds the byte values.
- Every function lists its parameters (with types; array parameters are `int a[]`, `int m[][3]`, `char s[]`, `str argv[]`), its locals, and a type for every temporary. Temps are `t1...` per function, labels `L1...` unique in the file, source labels `L_<function>_<name>`.
- Types: `int` 4 bytes, `char` 1 byte (signed), `float` 4 bytes (IEEE single), `str` 4 bytes (address of a NUL-terminated string). `float` temps and variables go in `$f` registers, everything else in integer registers.
- Arrays are addressed as base + byte offset. `x = a[off]` loads an element of the declared element type of `a` (char loads sign-extend); `a[off] = y` stores it. A local array name is the address of its frame storage, a global array name the address of its `.data` storage, an array parameter holds the caller's base address. A `str` value is already an address, so `t = s[off]` on a `str` is a byte load.
- Calls: all arguments are evaluated first, then one `param` per argument left to right, then `call f, n`. Arrays and strings are passed as addresses. Return values go in the destination temp.
- Every function ends with a `return` (implicit ones are added), so control never falls off the end.

### Frame layout (from the symbol table, `python3 src/main.py FILE.c --semantic`)

Parameters come first, then locals in declaration order, each aligned to 4 bytes (a `char` or `char[n]` still takes a multiple of 4 bytes). `frame` in the function table is the total of these. Shadowed names are unique in the IR (`x`, `x.1`, `x.2`), so Phase 4 can treat the locals list as flat. Temporaries are NOT included in the frame size; Phase 4 gives them registers or spill slots after the locals. Globals are laid out the same way from offset 0 of the data area. The IR text does not carry the offsets, so Phase 4 should recompute them with the rule above (or import `symbol_table`).

### Intrinsics and MIPS syscalls

| Intrinsic | Use | MIPS syscall |
| --- | --- | --- |
| `print_int(x)` | `param x; call print_int, 1` | 1 (`$a0` = value) |
| `print_float(x)` | | 2 (`$f12`) |
| `print_str(addr)` | | 4 (`$a0` = address) |
| `print_char(c)` | | 11 |
| `read_int()` | `t = call read_int, 0` | 5 (result in `$v0`) |
| `read_float()` | | 6 (result in `$f0`) |
| `read_str(addr)` | `param a; call read_str, 1` | 8 (`$a0` buffer, `$a1` length) |
| `read_char()` | | 12 (result in `$v0`) |
| `atoi(addr)` | `t = call atoi, 1` | none: emit a small loop in the runtime prologue |

Syscall 8 reads a whole line, while the interpreter's `read_str` reads one white-space-delimited token like `scanf("%s")`; the generator already skips white space for `%c` the same way. If Phase 4 needs token semantics it must trim the line (or write a small token reader in MIPS). Syscall 10 (exit) ends the program after `main` returns.

## How the features are lowered

### Lambdas

1. The parser gives a `LambdaDeclaration`; no new IR op, interpreter case or MIPS code exists for lambdas.
2. `stmt_LambdaDeclaration` (semantic pass) copies each captured scalar into a hidden local `__cap_<f>_<k>` at the definition point (C++ by-value rule).
3. The body becomes a global function `__lambda_<f>_<line>` whose parameters are the lambda parameters followed by the captures; it is analysed at once and appended to the program.
4. The return type is deduced from the first `return` (`fn_ret = None` means "deduce"); no `return` gives `void`.
5. A call `f(a)` is rewritten in `expr_FunctionCall` to `__lambda_f_N(a, __cap_f_k...)`; using `f` as a value is rejected (`unsupported feature`).

### Structs

1. Structs exist only in the semantic pass (`StructType` in `type_system.py`, tag table `self.structs`); the IR, interpreter and MIPS code know nothing about them.
2. `struct P p;` declares one ordinary variable `p.x`, `p.y`, ... (names with a dot cannot clash with user names) and replaces the declarator by those member declarators. `struct P a[3]` gives arrays `a.x[3]`; a member array gets the struct dimensions in front.
3. `p.x` and `a[i].x` are rewritten in place (`expr_MemberAccess`) to the identifier `p.x` or the array access `a.x[i]`, so lvalue checks, `scanf("&p.x")` and the IR generator treat them as plain variables.
4. `a = b` becomes one assignment per member and per member-array element (`n.copies`, emitted by `visit_Assignment`); subscripts must be free of side effects because they are evaluated once per copy.
5. `sizeof` uses C layout (`char` 1-aligned, other members 4-aligned); `union`, `->`, nested structs, struct parameters and results are rejected with `unsupported feature`.

### Pointers

1. A pointer value is an address in an ordinary register. New IR types `int*`, `float*`, `str*`, `int**`, ... (`str` is still `char*`; the element type is the name minus one `*`, see `tac.ir_elem`). `load`/`store` through a pointer use the same instructions as arrays: the element type comes from the base's IR type.
2. Three new operations keep the IR type classes apart: `r = p +p k` (pointer plus a byte offset, scaled by the element width in the IR generator), `p2i` and `i2p` (same bits; used for comparisons, `p - q`, truthiness and `NULL`). MIPS lowers all three to `addu`/`move`; the optimiser never folds `p2i`/`i2p`.
3. `&x` needs `x` in memory: a pre-scan (`scan_address_taken`) finds every name used with `&`, and those scalars are "boxed" (`Symbol.boxed`): the IR declares them as a 1-element array, reads become `load x[0]`, writes `store`, and `&x` is the array's base address. Boxed parameters arrive as `x.in` and are stored into the box at entry.
4. `*p` is `load p[0]`/`store p[0]`; `p[i]` is the array-access path with the pointee width as stride; `&a[i]` and `p + n` are `+p`; `p - q` is `(p2i p - p2i q) / width`.
5. `NULL` and a literal `0` convert to a pointer with `i2p`; an array decays to its base address; arrays and pointers are interchangeable as arguments. Not supported: pointers to arrays or structs, function pointers, global pointers initialised with an address.

### Rows and dynamic memory

1. A row `m[i]` of a multi-dimensional array is its address: `visit_ArrayAccess` computes base + `i * row size` with `+p` (the semantic arg check already accepted arrays of equal element type and trailing dimensions).
2. `void *` is `PointerType(VOID)`: it converts to and from every pointer, cannot be dereferenced, indexed or used in arithmetic; in the IR it is an ordinary `int*` address.
3. `(T *)e` casts a pointer, array or the constant 0 to a pointer. Converting between pointers of different IR types goes through `p2i`/`i2p`, so copy propagation can never hand a store the wrong element width.
4. malloc, calloc, realloc and free are written in C (`common/prelude.py`) and compiled with the program only when used: a first-fit free list, an 8-byte header `[size, next]`, blocks never split or merged. They sit on the builtin `__sbrk(n)`, an intrinsic `sbrk` = SPIM syscall 9 (a separate heap region in the TAC interpreter, a syscall in `mips_function.py` and `tools/mini_mips.py`).
5. calloc zeroes the block itself because freed blocks are reused; realloc returns the same block when it is big enough, otherwise malloc + copy + free. Not built: `new`/`delete`.

## Tests

- Feature suites with correct, edge and incorrect programs: `test/features/` (index in [../../test/FEATURE_TESTS.md](../../test/FEATURE_TESTS.md)); every correct and edge program is compiled to TAC, run in the interpreter and compared with the gcc output in `.expected`.
- Older whole programs: `test/regression/`. Unit tests for this phase: `test_literals_ast.py`, `test_semantics.py`, `test_ir_basic.py`, `test_control_flow.py`, `test_arrays.py`, `test_calls_io.py`, `test_features.py` in `test/unit/`.
- `python3 test/run_tests.py` runs the semantic check on every program, compiles and runs the valid ones, and checks that each rejected program gives exactly the errors marked in it.

## Limitations

- `scanf` ends at end of input (the `at_eof` intrinsic) but does not detect an input mismatch such as letters for `%d`.
- An index outside an array is accepted and not diagnosed (undefined behaviour in C too). The interpreter does not bounds-check and its memory layout is not the frame layout, so an out-of-range access neither faults nor overwrites a neighbouring variable the way MIPS code would; tests stay in range.
- `double` is 32 bits: gcc evaluates `float * 0.1` in double precision, this compiler rounds every float operation, so a non-exact double literal mixed into float arithmetic can differ in the last digit. Use the `f` suffix.
- Argument evaluation order is left to right (unspecified in C).
- The complete list of deviations and assumptions is [../../docs/ASSUMPTIONS.md](../../docs/ASSUMPTIONS.md).
