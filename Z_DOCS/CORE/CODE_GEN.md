# Code Generation (`codegen.c`)

## What this file does
This is the final stage. It walks the (already semantic-checked) AST
and writes out real, compilable **C code** to `output/output.c`. It
also calls into `mutate.c` along the way to rename variables and
sprinkle in junk code, so the generated C doesn't look like a direct
1-to-1 translation.

## Globals
```c
FILE *output_file;
int indent_level = 0;
```
`output_file` is shared across every generation function so nothing
needs to pass a file pointer around. `indent_level` tracks how deep
the current C code is nested, used by `write_indent()` to print the
right number of 4-space blocks before each line.

## `generate_expr()` — writes expressions
Handles the "value-producing" parts of the tree:
| Node | Output |
|---|---|
| `NODE_NUMBER` | the number itself, e.g. `42` |
| `NODE_STRING` | the string in quotes, e.g. `"hi"` |
| `NODE_IDENTIFIER` | the **mutated** variable name (via `get_or_create_mutated_name`) |
| `NODE_BINOP` (`OP_NOT`) | `(!<expr>)` |
| `NODE_BINOP` (other ops) | `(<left> <op> <right>)`, always wrapped in parens |

Every identifier reference goes through
`get_or_create_mutated_name()`, so the same source variable always
maps to the same generated name throughout the file — see `MUTATE.md`.

Every binary result is wrapped in parentheses. This is deliberate and
safe: it means operator precedence from the original ShiftLang source
doesn't need to be re-derived — the parens make grouping explicit in
the output C, regardless of how deeply nested the expression is.

## `generate_statement()` — writes statements
| Node | Output pattern |
|---|---|
| `NODE_ASSIGN` | `int <name> = <expr>;` |
| `NODE_PRINT_EXPR` (string) | `printf("<text>\n");` |
| `NODE_PRINT_EXPR` (other) | `printf("%d\n", <expr>);` |
| `NODE_INPUT` | `int <name>;` then `scanf("%d", &<name>);` |
| `NODE_IF` | `if (<cond>) { ... }` with optional `else { ... }` |
| `NODE_WHILE` | translated into a C `for (<cond>) { ... }` (see note below) |
| `NODE_FOR` | `for (int <init>; <cond>; <update>) { ... }` |
| `NODE_BREAK` | `break;` |
| `NODE_CONTINUE` | `continue;` |
| `NODE_STATEMENT_LIST` | maybe inject junk code, then generate the statement, then recurse into `next` |

### Note on `NODE_WHILE`
It's generated as a C `for (<cond>) { ... }`, which — because the init
and update clauses are left empty — behaves exactly like a C `while`
loop. This works correctly but is a slightly unusual stylistic choice;
worth knowing if you're reading the generated `output.c` and wondering
why a ShiftLang `while` shows up as a `for`.

### Note on `NODE_FOR`
Every `.sc` `for` loop always declares its loop variable fresh
(`int <name> = ...`), since the ShiftLang grammar requires the init
clause to start with `set`. The update clause is generated as a bare
assignment expression (`<name> = <expr>`), which matches how
`parser.y` always produces a `NODE_ASSIGN` there.

### Note on junk injection
```c
case NODE_STATEMENT_LIST:
    if (node->data.statement_list.statement) {
        if (rand() % 2 == 0)
            inject_junk_code(output_file);
        generate_statement(node->data.statement_list.statement);
    }
    if (node->data.statement_list.next)
        generate_statement(node->data.statement_list.next);
    break;
```
Before roughly half of all statements (50/50 coin flip via `rand()`),
`inject_junk_code()` (from `mutate.c`) writes extra, harmless C code
into the output — dead variables, unreachable branches, etc. This is
the "metamorphic" part of ShiftC: the generated C changes shape between
runs even for the exact same `.sc` input, without changing what the
program actually does.

## `generate_code()` — the entry point
Called once from `main.c` with the AST root. It:
1. Makes sure an `output/` directory exists (`mkdir` if missing).
2. Opens `output/output.c` for writing.
3. Writes the standard C headers (`stdio.h`, `stdlib.h`) and opens
   `int main() {`.
4. Sets `indent_level = 1` and calls `generate_statement(root)`, which
   recursively writes the entire program body.
5. Writes `return 0;` and the closing `}`.
6. Closes the file and prints next-step instructions to the terminal
   (`gcc output.c -o program`, `./program`).

## Output example
ShiftLang:
```
set x = 10
print (x)
```
Roughly becomes (mutated names and junk code will vary each run):
```c
#include <stdio.h>
#include <stdlib.h>

int main() {
    int mehedi_042_x = 10;
    printf("%d\n", mehedi_042_x);
    return 0;
}
```

## Related files
- `codegen.h` — public interface: just `generate_code(root)`.
- `mutate.c` / `mutate.h` — supplies `get_or_create_mutated_name()`
  and `inject_junk_code()`, used throughout this file.
- `ast.h` — the node types this file switches on.
- `main.c` — calls `generate_code()`, then runs `gcc` on the result.