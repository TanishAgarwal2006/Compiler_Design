# How the compiler translates a program

This page explains how the checked AST becomes three-address code (TAC), construct by construct. For each one it gives
the rule, the method that implements it (`src/phase3_intermediate_code/ir_generator.py`), a flowchart of the generated code and the
TAC shape. TAC shapes use symbolic labels (`test`, `body`, `end`); the real output numbers them `L1`, `L2`, ... and temps `t1`, `t2`, ....

![Compiler architecture](diagrams/compiler-architecture.svg)

## 1. A multi-pass compiler

Each phase finishes before the next starts, and each hands over one complete structure:

| Pass | Reads | Produces | Why it is its own pass |
| --- | --- | --- | --- |
| Lexer | characters | tokens | no context needed |
| Parser | tokens | AST | grammar only; a syntax error stops here |
| Semantic analysis | AST | checked AST (types, symbols, constants, frame offsets) | needs the whole tree: a function may be used before it is defined |
| TAC generation | checked AST | TAC | types are already known, so no guessing |
| Optimiser, allocator, MIPS | TAC | assembly | each works on one function at a time |

The generator never checks types; it trusts the annotations (`ctype`, `symbol`, `const_value`) left by the semantic pass.

## 2. Condition-directed code

Booleans are not computed and then tested. `cond(B, t, f)` emits code that **jumps** to label `t` when `B` is true and to `f` when false,
so `if`, `while`, `for`, `&&`, `||` and `!` all share one routine:

```python
def cond(self, n, t, f):
    if constant:            goto t or f
    elif n is  !B1:         cond(B1, f, t)                 # swap the targets
    elif n is  B1 && B2:    mid = label; cond(B1, mid, f); label mid; cond(B2, t, f)
    elif n is  B1 || B2:    mid = label; cond(B1, t, mid); label mid; cond(B2, t, f)
    elif n is  E1 relop E2: if E1 relop E2 goto t ; goto f
    else:                   v = expr(n); if v != 0 goto t ; goto f
```

```mermaid
flowchart LR
    A["a && b"] -->|"cond(a, mid, f)"| M["mid:"]
    M -->|"cond(b, t, f)"| T(["t"])
    A -->|false| F(["f"])
    M -->|false| F
```

Short-circuit evaluation falls out for free: `b` is only reached through `mid`.

## 3. Expressions

`expr(n)` returns the name of a variable, a temp or a constant that holds the value, emitting instructions as needed.

| Source | TAC | Method |
| --- | --- | --- |
| `a + b * c` | `t1 = b * c` then `t2 = a + t1` | `visit_BinaryOp` |
| `x = y` | `x = y` (a `copy`) | `visit_Assignment` + `lvalue` |
| `x += e` | `t1 = x + e` then `x = t1` | `visit_Assignment` |
| mixed `int` and `float` | `t1 = i2f i` then `t2 = t1 +f f` | `convert` inserts `i2f`, `f2i`, `i2c` |
| `x++` (value used) | `t1 = x` ; `t2 = x + 1` ; `x = t2` ; result `t1` | `incdec` |
| `-x`, `~x`, `!x` | `neg`, `compl`, `not` | `visit_UnaryOp` |
| `bool b = e` | `t1 = e != 0` then `b = t1` (a constant folds to 0/1) | `convert` into `BOOL` |
| `a && b` as a value | 0/1 materialised through `cond` | `bool_value` |
| `c ? x : y` | both arms copy into one temp | `visit_ConditionalExpression` |

## 4. Statements

### 4.1 `if` and `if-else`

```mermaid
flowchart TB
    C["cond(B, then, else)"] -->|true| T["then: S1"]
    C -->|false| E["else: S2"]
    T --> G["goto end"]
    G --> END(["end:"])
    E --> END
```

```
      <cond B → then / else>
then: <S1>
      goto end            (only when there is an else)
else: <S2>
end:
```

### 4.2 `while` and `until`

`visit_WhileStatement` and `visit_UntilStatement` share `while_loop`; `until` is the same code with the two targets swapped.

```mermaid
flowchart TB
    T["test: cond(B, body, end)"] -->|true| B["body: S1"]
    B --> J["goto test"]
    J --> T
    T -->|false| E(["end:"])
```

```
test: <cond B → body / end>
body: <S1>
      goto test
end:
```

`while (i < 10) i = i + 1;` becomes `test: if i < 10 goto body; goto end; body: t1 = i + 1; i = t1; goto test; end:`.
For `until (i >= 10)` the condition is the same, but the jump targets are `end` (true) and `body` (false).

### 4.3 `do-while` and `do-until`

The body comes first, so it always runs once; `continue` jumps to `test`.

```
body: <S1>
test: <cond B → body / end>      (do-until: → end / body)
end:
```

### 4.4 `for`

```mermaid
flowchart TB
    I["init"] --> T["test: cond(B, body, end)"]
    T -->|true| B["body: S1"]
    B --> U["update: E3"]
    U --> J["goto test"]
    J --> T
    T -->|false| E(["end:"])
```

```
      <init>
test: <cond B → body / end>      (omitted condition = loop forever)
body: <S1>
update: <E3>
      goto test
end:
```

`continue` inside the body jumps to `update`, not to `test`.

### 4.5 `switch`

All case tests come first, then the bodies in source order, so fall-through needs no extra code.

```
      t = <expression>                 (a variable is copied: the body may change it)
      if t == 1 goto case1
      if t == 2 goto case2
      goto default_or_end
case1: <body 1>
case2: <body 2>                         (no break: falls through to here)
end:
```

`break` is `goto end`. `continue` skips switches and jumps to the nearest enclosing loop.

### 4.6 `break`, `continue`, `goto`, labels

The generator keeps a stack of `(break_label, continue_label)` pairs. A loop pushes both, a `switch` pushes `(end, None)`.
`goto name` becomes `goto L_<function>_<name>` and `name:` the matching label, so labels of different functions cannot collide.

### 4.7 `return`

`return e;` converts `e` to the function's return type (so `bool` and `char` returns are normalised) and emits `return t`.

## 5. Arrays

`a[i][j]` is one `load`/`store` with a **byte offset** computed from the dimensions:

```
int m[3][4];      m[i][j]  →  t1 = i * 16 ; t2 = j * 4 ; t3 = t1 + t2 ; t4 = m[t3]
```

Constant indexes fold into one number (`m[1][2]` is `m[24]`); a `char *` value indexes bytes. Array parameters are passed as an address.

## 6. Calls and I/O

| Source | TAC |
| --- | --- |
| `f(a, b)` | arguments evaluated left to right, then `param t1`, `param t2`, `t3 = call f, 2` |
| `printf("x=%d\n", x)` | all arguments are evaluated first; then each piece is printed in order: `param str0`, `call print_str, 1` (literal text lives in the data section), `param x`, `call print_int, 1`, `param str1`, `call print_str, 1` |
| `scanf("%d", &x)` | `t1 = call read_int, 0` then `x = t1` |
| `v = scanf("%d", &x)` (value used) | adds `t = call at_eof, 0 ; if t != 0 goto done` before each conversion and a counter; returns the count, or -1 at EOF |
| `static int n;` in a function | not code: a data-area global `<function>__n`, initialised once |

## 7. Where to find each rule

| Construct | Method in `ir_generator.py` |
| --- | --- |
| conditions, `&&`, `\|\|`, `!` | `cond`, `bool_value` |
| `if` / loops / `for` / `switch` | `visit_IfStatement`, `while_loop`, `do_loop`, `visit_ForStatement`, `visit_SwitchStatement` |
| `break` / `continue` / `goto` | `visit_JumpStatement`, `visit_LabeledStatement` |
| assignment, `++`, conversions | `visit_Assignment`, `incdec`, `convert` |
| struct assignment `a = b` | `visit_Assignment` (emits the member copies prepared by the semantic pass) |
| lambda definition (capture copies; the body is a separate global function) | `visit_LambdaDeclaration` |
| arrays | `address`, `visit_ArrayAccess`, `lvalue` |
| calls, `printf`, `scanf` | `visit_FunctionCall`, `printf`, `scanf`, `scan_items` |
| globals and static locals | `global_declaration`, `add_global`, `visit_Declaration` |

To see the real TAC for any program: `bin/compiler prog.c -o prog.ir` (unoptimised) or `--opt-tac -O2` (optimised).

| Construct | Generated by |
| --- | --- |
| row of a 2-D array `m[i]` as an argument | `visit_ArrayAccess` (`+p base, offset`) |
| `__sbrk(n)` (used by the malloc prelude) | `simple_builtin` -> `call sbrk` |
