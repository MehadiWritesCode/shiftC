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
- **String**: double-quoted (`"like this"`).
- **Identifier**: `[a-zA-Z_][a-zA-Z0-9_]*`

A string literal is a valid `expr` anywhere an `expr` is expected — for
example `set x = "hello"` parses fine — but it's only meaningfully
supported with `print`. Using a string anywhere else (assignment,
arithmetic, condition) parses but generates invalid C (e.g.
`int x = "hello";`), which will fail at the `gcc` step.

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
- The init clause must use `set`.
- The update clause is any `statement` — commonly `i++`/`i--`, but a
  `set` re-assignment like `set i = i + 2` is equally valid there.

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
- String arithmetic or string variables used outside `print`

## Semantic checks (enforced by `ir.c`, at compile time before codegen)
- **Undeclared variable use** → hard error, compilation stops
- **Division or modulo by literal 0** → hard error, compilation stops
- No scoping — every `set`/`input` declares into one flat, whole-program
  symbol table (a variable declared inside an `if` or loop is visible
  everywhere after that point).

## Test file index
| File | Covers |
|---|---|
| `hello.sc` | basic `set`, arithmetic, `print` |
| `io.sc` | `input`, `print` |
| `ifelse.sc` | `if` / `else` |
| `operator.sc` | arithmetic + comparison operators |
| `logical_operator.sc` | `&&` `\|\|` `!` |
| `whileloop.sc` | `while` |
| `forloop.sc` | `for` |
| `break-continue.sc` | `break`, `continue` |
| `inc_dec_operator.sc` | `++`, `--` |
| `nested_ifelse.sc` | nested `if` (good for mutation/indent testing) |
| `string_literal.sc` | string literals |
| `comments.sc` | `//` and `/* */` |
| `combine_fetaures.sc` | multiple features combined |
| `test.sc` | general scratch/testing file |

> Update this table if you add, rename, or remove files in `tests/`.

Run any of them with:
```
./shiftc tests/<file>.sc
```