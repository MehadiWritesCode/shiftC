# ShiftLang (.sc) — Syntax & Semantics Reference

Derived directly from `src/lexer.l` and `src/parser.y`. This is what the
parser actually accepts — nothing more.

## Keywords
`set` `print` `if` `else` `while` `for` `input` `break` `continue`

## Variable declaration & assignment
```
set x = 10
set y = x + 5
```
- Always starts with `set`.
- Re-assignment uses `set` again: `set x = x + 1` (no bare `x = 5` — the
  grammar requires the `SET` token before an assignment).

## Input / Output
```
input x          // reads an int into x, declares it if new
print (expr)     // prints an int or a string literal
```
- `print` requires parentheses around its argument.
- `input` does not take parentheses.

## Data types
- **Number**: integers only (`[0-9]+`), no floats.
- **String**: double-quoted (`"like this"`), used only with `print`.
- **Identifier**: `[a-zA-Z_][a-zA-Z0-9_]*`

## Operators (by precedence, low → high)
```
||                  (OR)
&&                  (AND)
!                   (NOT, right-assoc, prefix)
== != > < >= <=      (comparison)
+  -                 (additive)
*  /  %              (multiplicative)
++  --               (postfix, right-assoc)
```
- `!expr` — logical NOT (no parens required, but usually clearer with them)
- `x++` / `x--` — postfix only, written as a **statement**, not inside an
  expression (`IDENTIFIER INCREMENT` is its own statement rule)

## Conditionals
```
if (cond) {
    ...
}

if (cond) {
    ...
} else {
    ...
}
```
- Braces are **mandatory**, even for a single statement.
- No `else if` chaining — you have to nest another `if` inside the `else`.

## Loops

### while
```
while (cond) {
    ...
}
```

### for
```
for (set i = 0; i < 5; i++) {
    ...
}
```
- Fixed 3-part form only: `set IDENT = expr ; expr ; statement`.
- The init clause must use `set`; the update clause must be a statement
  (typically `i++` or `i--`).

### Loop control
```
break
continue
```
- No arguments, no labels — always applies to the nearest enclosing loop.

## Comments
```
// single line
/* multi
   line */
```
- Skipped entirely by the lexer, never reach the parser.

## What's NOT supported (will fail to parse or fail semantic checks)
- Functions / procedures
- Arrays or any composite type
- Floats / doubles
- `else if` chains (must nest instead)
- Bare re-assignment without `set`
- String arithmetic or string variables outside of `print`

## Semantic checks (enforced by `ir.c`, at compile time before codegen)
- **Undeclared variable use** → hard error, compilation stops
  (see `tests/13_error_undeclared.sc`)
- **Division or modulo by literal 0** → hard error, compilation stops
  (see `tests/14_error_div_zero.sc`)
- No scoping — every `set`/`input` declares into one flat, whole-program
  symbol table (a variable declared inside an `if` or loop is visible
  everywhere after that point).

## Test file index
| File | Covers |
|---|---|
| `01_basic_vars.sc` | `set`, arithmetic, `print` |
| `02_input_output.sc` | `input`, `print` |
| `03_if_else.sc` | `if` / `else` |
| `04_operators.sc` | all arithmetic + comparison operators |
| `05_logical_ops.sc` | `&&` `\|\|` `!` |
| `06_while_loop.sc` | `while` |
| `07_for_loop.sc` | `for` |
| `08_break_continue.sc` | `break`, `continue` |
| `09_increment_decrement.sc` | `++`, `--` |
| `10_nested_structures.sc` | nested `if`/`for` (good for mutation/indent testing) |
| `11_strings.sc` | string literals |
| `12_comments.sc` | `//` and `/* */` |
| `13_error_undeclared.sc` | **negative test**: semantic error |
| `14_error_div_zero.sc` | **negative test**: semantic error |
| `15_full_stress_test.sc` | everything combined — best for mutation + junk-injection testing |

Run any of them with:
```
./shiftc tests/<file>.sc
```