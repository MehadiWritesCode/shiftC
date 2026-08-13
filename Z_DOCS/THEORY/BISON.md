# Bison — Theory & Notes

## What is Bison?
Bison is a tool that generates a **parser** automatically from
grammar rules you write. It takes the tokens produced by Flex and
checks whether they form a valid program, according to rules you
define.

```
You write grammar  ->  parser.y
Bison generates     ->  parser.tab.c + parser.tab.h (C code)
GCC compiles         ->  parser ready!
```

Flex answers "what are the pieces?" (tokens).
Bison answers "do these pieces fit together correctly?" (grammar).

---

## How to Run Bison

```bash
bison -d parser.y              ->  generates parser.tab.c + parser.tab.h
gcc parser.tab.c lex.yy.c -lfl ->  compiles parser + lexer together
```

The `-d` flag is important — it tells Bison to also generate the
header file (`parser.tab.h`) containing token definitions, which the
lexer needs to `#include`.

---

## parser.y File Structure

```
%{
   Section 1: C headers and declarations
%}

   Section 2: Bison declarations
   (%union, %token, %type, precedence rules)

%%
   Section 3: Grammar rules (Pattern -> Action)
%%

   Section 4: Supporting C functions
```

---

## Section 1 — %{ %}

Same idea as in Flex — raw C code, usually includes and forward
declarations.

```c
%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

void yyerror(const char *s);
int yylex();

ASTNode *root = NULL;
%}
```

---

## Section 2 — Declarations

### %union
Every token or grammar rule can carry a different "type" of value —
a number, a string, or a pointer to something bigger like an AST
node. `%union` lists every possible type in one place.

```c
%union {
   int number;
   char *name;
   struct ASTNode *node;
}
```

### %token
Declares the names of tokens (the same names returned by the lexer).

```c
%token SET PRINT IF ELSE WHILE
%token PLUS MINUS MUL DIV
%token <number> NUMBER
%token <name> IDENTIFIER
```
`<number>` and `<name>` tell Bison which field of the `%union` this
token's value goes into.

### %type
Same idea as `%token`, but for grammar rules (not tokens) that
produce a value — usually an AST node.

```c
%type <node> program statement expr
```

### Precedence & associativity
```c
%left OR
%left AND
%right NOT
%left PLUS MINUS
%left MUL DIV MOD
```
- Order = precedence, **lowest listed first, highest listed last**.
- `%left` = groups left to right (`a - b - c` = `(a - b) - c`)
- `%right` = groups right to left (used for prefix/unary-style ops)

This solves the classic ambiguity problem: without precedence rules,
`1 + 2 * 3` could be parsed as `(1 + 2) * 3` or `1 + (2 * 3)` — Bison
wouldn't know which. Precedence tells it `*` binds tighter than `+`.

---

## Section 3 — Grammar Rules

Each rule has a **left-hand side** (a nonterminal, like `expr`) and
one or more **right-hand sides** (patterns of tokens/nonterminals),
each with an action.

```
nonterminal:
    pattern1  { action1 }
  | pattern2  { action2 }
  | pattern3  { action3 }
;
```

### Example: expr rule
```c
expr:
   expr PLUS expr   { $$ = create_binop_node(OP_PLUS, $1, $3); }
 | NUMBER            { $$ = create_number_node($1); }
 | IDENTIFIER        { $$ = create_identifier_node($1); }
;
```

### What `$$`, `$1`, `$2`, `$3` mean
```
expr PLUS expr   { $$ = create_binop_node(OP_PLUS, $1, $3); }
 |     |    |
 $1   $2   $3

$1 -> value of the first expr (left side)
$2 -> value of PLUS (usually unused, it's just a symbol)
$3 -> value of the second expr (right side)
$$ -> value this whole rule produces, passed up to whatever used it
```
Think of `$1`, `$2`, `$3`... as positional references to each symbol
on the right-hand side, in order. `$$` is what you're building and
handing back.

---

## How Bison Builds a Tree

Every time a rule's action runs, it usually builds one node and
returns it via `$$`. Since rules can be made of other rules
(`expr PLUS expr` — an `expr` made of two smaller `expr`s), the
result is a tree built bottom-up: small pieces get matched first,
then combined into bigger pieces.

```
Input: 1 + 2 * 3

Step 1: NUMBER(1) matches expr -> Number(1)
Step 2: NUMBER(2) matches expr -> Number(2)
Step 3: NUMBER(3) matches expr -> Number(3)
Step 4: expr MUL expr matches (2 * 3, higher precedence)
        -> BinOp(*, Number(2), Number(3))
Step 5: expr PLUS expr matches (1 + [2*3])
        -> BinOp(+, Number(1), BinOp(*, Number(2), Number(3)))

Final tree:
        (+)
       /   \
      1    (*)
          /   \
         2     3
```

---

## Section 4 — Supporting Functions

### yyerror()
Called automatically whenever the tokens don't match any grammar
rule.

```c
void yyerror(const char *s) {
    fprintf(stderr, "Syntax error: %s\n", s);
}
```

### yyparse()
This function is **auto-generated** by Bison — you don't write it
yourself. It's the main entry point your `main.c` calls to start
parsing:

```c
int result = yyparse();
// result == 0  -> success
// result != 0  -> syntax error occurred
```

---

## Conflicts — What Can Go Wrong

### Shift/Reduce Conflict
Bison isn't sure whether to keep reading more tokens ("shift") or
finish the current rule now ("reduce"). Precedence declarations
(`%left`, `%right`) are exactly what resolve most of these
automatically — that's their main purpose.

### Reduce/Reduce Conflict
Bison isn't sure which of two rules to finish with, because both
match. Usually a sign the grammar itself is ambiguous and needs to be
rewritten — precedence can't always fix this one.

Bison will print warnings about unresolved conflicts when you run it;
worth paying attention to even if the build still succeeds.

---

## Common Errors

```
Error                              Fix
────────────────────────────────────────────────────────
conflicts: N shift/reduce           check precedence rules,
                                    may still work but verify
                                    grammar behaves as expected

undefined reference to yylex        make sure lex.yy.c is
                                    compiled/linked in

undeclared token                    add it to %token in parser.y

$1/$3 type mismatch                 check %union / %type match
                                    the token's declared type

parser.tab.h not found by lexer.l   run bison with -d flag
```

---

## Build Commands

```bash
bison -d src/parser.y -o src/parser.tab.c
                                  ->  generates parser.tab.c + parser.tab.h

gcc src/parser.tab.c src/lex.yy.c ... -o shiftc
                                  ->  compile everything together

make                              ->  build full project
```

---

## Related files
- `PARSER.md` — how ShiftC's actual `src/parser.y` implements these ideas.
- `FLEX.md` — the previous stage, which produces the tokens Bison consumes.
- `AST.md` — the tree structure Bison's actions build (`create_*` calls).