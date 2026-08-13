# AST — Abstract Syntax Tree (`ast.h`, `ast.c`)

## What this is
The AST is the tree data structure that represents a ShiftLang
program after parsing. Every piece of code — a variable, an `if`
statement, a loop — becomes one `ASTNode` in this tree. The parser
(`parser.y`) builds the tree, and later stages (`ir.c`, `codegen.c`)
walk through it to check and generate code.

## The `ASTNode` struct
```c
struct ASTNode {
    NodeType type;
    union {
        ... one struct per node type ...
    } data;
};
```
Every node has a `type` field saying what kind of node it is
(`NODE_NUMBER`, `NODE_IF`, etc.), and a `union` holding only the data
relevant to that type. Only one part of the union is valid at a time,
based on `type` — this saves memory since a node is never more than
one kind of thing at once.

## Node types
| Type | Meaning | Data it holds |
|---|---|---|
| `NODE_NUMBER` | an integer literal | `value` (int) |
| `NODE_STRING` | a string literal | `value` (char*) |
| `NODE_IDENTIFIER` | a variable reference | `name` (char*) |
| `NODE_BINOP` | a binary/unary operation | `op`, `left`, `right` |
| `NODE_ASSIGN` | `set x = expr` | `name`, `expr` |
| `NODE_PRINT_EXPR` | `print (expr)` | `expr` |
| `NODE_INPUT` | `input x` | `name` |
| `NODE_BREAK` | `break` | (nothing) |
| `NODE_CONTINUE` | `continue` | (nothing) |
| `NODE_IF` | `if / else` | `cond`, `then_body`, `else_body` |
| `NODE_WHILE` | `while` loop | `cond`, `body` |
| `NODE_FOR` | `for` loop | `init`, `cond`, `update`, `body` |
| `NODE_STATEMENT_LIST` | a chain of statements | `statement`, `next` |

Note: the `NodeType` enum also contains `OP_MOD`, `OP_AND`, `OP_OR`,
`OP_NOT` at the end — these are leftover/misplaced values from an
earlier version. They aren't used as node types; the actual operator
tags used by `NODE_BINOP` come from the separate `BinOpType` enum.
This is a bit of a rough edge in the codebase worth cleaning up later.

## `BinOpType` — operators for `NODE_BINOP`
```c
OP_PLUS, OP_MINUS, OP_MUL, OP_DIV,
OP_EQUAL, OP_NOT_EQUAL, OP_GREATER, OP_LESS,
OP_GREATER_EQUAL, OP_LESS_EQUAL
```
Note: `%`, `&&`, `||`, and `!` are handled by parser actions using the
stray `OP_MOD` / `OP_AND` / `OP_OR` / `OP_NOT` values from `NodeType`
mentioned above (since `BinOpType` doesn't define its own). This
works because C enums are just integers under the hood, but it means
the two enums are silently sharing value space — another rough edge
worth fixing (ideally `BinOpType` should define all its own operators).

## Constructor functions (`ast.c`)
Every node type has a matching `create_*` function:
```c
create_number_node(value)
create_string_node(value)
create_identifier_node(name)
create_binop_node(op, left, right)
create_assign_node(name, expr)
create_input_node(name)
create_break_node()
create_continue_node()
create_if_node(cond, then_body, else_body)
create_while_node(cond, body)
create_for_node(init, cond, update, body)
create_statement_list(statement, next)
create_print_expr_node(expr)
```
Each one:
1. Calls `new_node(type)`, which `malloc`s an `ASTNode` and exits with
   an error message if allocation fails.
2. Fills in the relevant fields of the `union`.
3. Returns the pointer.

Strings (`name`, string literal values) are copied with `strdup()` so
the AST owns its own memory, separate from whatever the lexer had.

## `print_ast()`
A debug/visualization function. Walks the tree recursively and prints
a readable, indented view of it — used by `main.c` right after parsing
to show the user what was understood from their `.sc` file.
```
Assign: x =
  Number: 10
```
Each node type has its own case in the big `switch` inside
`print_ast`, printing itself and then recursing into its children with
one extra level of indent.

## How the tree connects statements
`NODE_STATEMENT_LIST` is how a sequence of statements becomes a tree
instead of a flat array — it's essentially a **linked list** made of
AST nodes: each list node points to one real statement and to the
next list node. `print_ast`, `semantic_check`, and `generate_statement`
all walk this list the same way: process `statement`, then recurse
into `next`.

## Related files
- `parser.y` — the only place that actually calls these `create_*`
  functions, while building the tree during parsing.
- `ir.c` — walks the tree read-only, to check for errors.
- `codegen.c` — walks the tree read-only, to emit C code.