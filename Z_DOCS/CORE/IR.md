# IR / Semantic Analysis (`ir.c`)

## What this file does
"IR" here stands for the semantic-analysis stage that runs after
parsing and before code generation. This file does **not** produce a
separate intermediate representation format — it walks the existing
AST and checks it makes sense, while building a symbol table of every
declared variable. If something is wrong (undeclared variable,
division by zero), it stops the whole program with a clear error
message.

## The symbol table
```c
typedef struct {
    char *name;
    int value;
} Symbol;

Symbol *symbols = NULL;
int symbol_count = 0;
int symbol_capacity = 10;
```
A simple growable array of variable names. Note: `value` exists in the
struct but is never actually set or used anywhere in this file — the
symbol table currently only tracks **that a name was declared**, not
its runtime value (there's no interpreter here; actual value tracking
happens later, in the generated C code itself).

### Functions
| Function | What it does |
|---|---|
| `init_symbol_table()` | allocates the initial array |
| `variable_exists(name)` | linear search, returns 1/0 |
| `declare_variable(name)` | adds a name if not already present, grows the array (doubling) if full |
| `cleanup_symbol_table()` | frees every stored name, then the array itself |

Growth strategy: when `symbol_count >= symbol_capacity`, capacity is
doubled and `realloc`'d. Standard dynamic array pattern, same idea
used in `mutate.c`'s mutation table.

## `print_runtime_error()`
A shared formatted-error printer, used for both semantic errors here
and allocation failures. Takes an error type, a message, and a hint,
and prints all three inside a colored box (ANSI escape codes) to
`stderr`. Despite the name, it's used both for setup failures (memory
allocation) and true semantic errors (undeclared variable, div by
zero) — "runtime" here really means "before the generated program
runs," not "while the generated program runs."

## `semantic_check_expr()` — checks expressions
Walks any `expr` subtree (numbers, strings, identifiers, binops) and:
- **`NODE_IDENTIFIER`**: confirms the variable was declared earlier
  (via `variable_exists`). If not, prints an error and calls `exit(1)`
  immediately — compilation stops here, nothing after this point runs.
- **`NODE_BINOP`**: recursively checks both sides first. Then, if the
  operator is `OP_DIV` or `OP_MOD` and the right-hand side is a
  **literal** `0` (a `NODE_NUMBER` with `value == 0`), it errors out.
  Note this only catches literal zero — `set y = 0` then `x / y` is
  *not* caught, since the check only looks at the AST node type, not
  the variable's value (there's no value-tracking at this stage).

## `semantic_check()` — checks statements
Walks the whole statement tree. For each type:
| Node | What happens |
|---|---|
| `NODE_ASSIGN` | check the expr, then declare the variable |
| `NODE_INPUT` | declare the variable (no expr to check) |
| `NODE_PRINT_EXPR` | check the expr |
| `NODE_IF` | check cond, recurse into then/else bodies |
| `NODE_WHILE` | check cond, recurse into body |
| `NODE_FOR` | recurse into init (as a statement), check cond, recurse into update (as a statement), recurse into body |
| `NODE_BREAK` / `NODE_CONTINUE` | nothing to check |
| `NODE_STATEMENT_LIST` | recurse into `statement`, then recurse into `next` |

Important: because everything shares **one flat symbol table**, a
variable declared inside an `if` block, loop body, or even a `for`
loop's `init` clause becomes visible to any code that runs
semantic-check *after* it — there is no concept of scope or block
boundaries. This matches what's documented in `SYNTAX.md`.

## Unused globals
```c
int break_flag = 0;
int continue_flag = 0;
```
Declared at the top of the file but never referenced anywhere in the
current codebase. Likely left over from an earlier or planned
interpreter-style execution path. Safe to ignore, or worth removing if
cleaning up the code.

## Execution order (from `main.c`)
```
init_symbol_table();
semantic_check(root);
// ... only if no exit(1) happened ...
init_mutator();
generate_code(root);
cleanup_symbol_table();
cleanup_mutation_table();
```
Semantic checking always happens fully before any C code is written,
so a bad `.sc` file never reaches `codegen.c`.

## Related files
- `ir.h` — public interface: `init_symbol_table`, `semantic_check`,
  `cleanup_symbol_table`.
- `ast.h` — the node types this file switches on.
- `codegen.c` — runs only after this file gives a clean pass.