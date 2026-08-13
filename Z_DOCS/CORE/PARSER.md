# Parser (`src/parser.y`)

## What this file does
The parser takes the stream of tokens produced by the lexer
(`lexer.l`) and checks whether they form valid ShiftLang code, based
on a set of grammar rules. If the tokens are valid, it builds an
**AST** (Abstract Syntax Tree) — a tree structure representing the
program, ready for the next stages (`ir.c`, `codegen.c`).

Built using **Bison**.

## The `%union`
```c
%union {
   int number;
   char *name;
   struct ASTNode *node;
}
```
Bison needs to know every possible "type" a token or grammar rule can
carry. A token might carry a number (`NUMBER`), a name (`IDENTIFIER`,
`STRING`), or an already-built AST node (`expr`, `statement`).

## Tokens
Declared with `%token`. These are the same names returned by the
lexer (`SET`, `PLUS`, `IDENTIFIER`, etc.). `%token <number> NUMBER`
and `%token <name> IDENTIFIER` tell Bison which field of the union to
use for that token.

## Precedence table
```
%left OR
%left AND
%right NOT
%left EQUAL NOT_EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%left PLUS MINUS
%left MUL DIV MOD
%right INCREMENT DECREMENT
```
Listed from **lowest to highest** precedence. This resolves ambiguous
expressions like `a || b && c` (AND binds tighter than OR, so it
becomes `a || (b && c)`), and decides associativity (`%left` = groups
left-to-right, `%right` = groups right-to-left).

## Grammar structure

### `program`
The entry rule. A program is just a `statement_list`. The result is
stored in the global `root` pointer, which `main.c` and everything
downstream uses.

### `statement_list`
A linked list of statements. Built using `create_statement_list`,
which produces an `ASTNode` of type `NODE_STATEMENT_LIST` — each node
holds one statement and a pointer to the next one.

### `statement`
Covers every kind of statement ShiftLang supports:
| Grammar rule | AST node created |
|---|---|
| `BREAK` | `NODE_BREAK` |
| `CONTINUE` | `NODE_CONTINUE` |
| `INPUT IDENTIFIER` | `NODE_INPUT` |
| `SET IDENTIFIER ASSIGN expr` | `NODE_ASSIGN` |
| `IDENTIFIER INCREMENT` | `NODE_ASSIGN` (rewritten as `x = x + 1`) |
| `IDENTIFIER DECREMENT` | `NODE_ASSIGN` (rewritten as `x = x - 1`) |
| `PRINT expr` | `NODE_PRINT_EXPR` |
| `IF (...) { ... }` | `NODE_IF` (else_body = NULL) |
| `IF (...) { ... } ELSE { ... }` | `NODE_IF` (else_body set) |
| `WHILE (...) { ... }` | `NODE_WHILE` |
| `FOR (set ...; ...; ...) { ... }` | `NODE_FOR` |

Note: `x++` and `x--` are not separate AST node types. They are
translated at parse time into an assignment node
(`x = x + 1` / `x = x - 1`), so the rest of the compiler (IR, codegen)
never needs to know increment/decrement exist as their own concept.

### `expr`
Covers all expressions: arithmetic, comparisons, logic, literals, and
identifiers. Every binary operator (`+`, `-`, `==`, `&&`, etc.) becomes
a `NODE_BINOP` with a `BinOpType` tag (`OP_PLUS`, `OP_EQUAL`, ...) and
left/right children. `NOT` is also implemented as a `NODE_BINOP` with
`OP_NOT`, but only `left` is used (`right` stays unused/NULL) — this
is handled specially later in `codegen.c`.

`LEFT_PAREN expr RIGHT_PAREN` just returns the inner expression
unchanged — parentheses don't create a new node, they only affect how
the grammar groups things.

## The `for` loop rule
```
FOR LEFT_PAREN SET IDENTIFIER ASSIGN expr SEMI expr SEMI statement
RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE
```
This is a fixed shape — `for (set i = 0; i < 5; i++) { ... }` — and
it directly builds a `NODE_FOR` with four parts: init, condition,
update, and body. There's no more flexible "any 3 statements" form.

## Error handling
```c
void yyerror(const char *s);
```
Called automatically by Bison whenever the tokens don't match any
grammar rule. `yyerror` in this file prints a formatted error box with
common ShiftLang usage patterns and quick tips, to help the user find
their mistake.

## Output of this file
Bison auto-generates `parser.tab.c` and `parser.tab.h` from this file.
`parser.tab.h` defines the token constants (`SET`, `PLUS`, ...) that
`lexer.l` includes and returns. The generated `yyparse()` function is
what `main.c` calls to kick off parsing.

## Related files
- `lexer.l` — produces the tokens this file consumes.
- `ast.h` / `ast.c` — defines and builds the `ASTNode` structures
  referenced throughout the grammar actions.
- `main.c` — calls `yyparse()` and reads the resulting `root`.