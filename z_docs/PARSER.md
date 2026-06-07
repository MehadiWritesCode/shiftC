# Parser — Theory & Notes

## What is a Parser?
A parser takes tokens from the Lexer and checks
if they follow the grammar rules of the language.

```
Lexer gives  ->  [SET] [ID(x)] [ASSIGN] [NUMBER(10)]
Parser checks -> does this follow grammar rules?
Result       ->  yes! this is a valid statement ✅
```

---

## Simple Analogy

```
English:
Words    ->  "I", "eat", "rice"
Sentence ->  "I eat rice"     ✅ correct order
             "eat rice I"     ❌ wrong order -> error

ShiftLang:
Tokens   ->  SET, ID(x), ASSIGN, NUMBER(10)
Statement -> "set x = 10"     ✅ correct order
             "= set 10 x"     ❌ wrong order -> error
```

---

## What is Grammar?

Grammar is a set of rules that defines what is valid.

```
ShiftLang Grammar:

statement  =  SET IDENTIFIER ASSIGN expr
statement  =  PRINT IDENTIFIER

expr       =  NUMBER
expr       =  IDENTIFIER
expr       =  expr + expr
expr       =  expr - expr
expr       =  expr * expr
expr       =  expr / expr
```

---

## What is Bison?

Bison is a Parser Generator tool.
Just like Flex generates a Lexer,
Bison generates a Parser automatically.

```
You write rules  ->  parser.y
Bison generates  ->  parser.tab.c + parser.tab.h
GCC compiles     ->  parser ready!
```

---

## parser.y File Structure

```
%{
   Section 1: C headers and declarations
%}

%union { }        <- token value types
%token            <- token declarations

%%
   Section 2: Grammar rules
%%

   Section 3: Supporting functions
```

---

## Section 1 — %union

Defines what types of values tokens can hold.

```c
%union {
    int ival;     <- for NUMBER tokens
    char *sval;   <- for IDENTIFIER tokens
}
```

This is exactly the same as yylval in lexer!
```
lexer.l  ->  yylval.ival = atoi(yytext);
parser.y ->  %union { int ival; }
             these must match!
```

---

## Section 1 — %token

Declares all tokens that Lexer can return.
This generates parser.tab.h which Lexer includes.

```c
%token SET PRINT IF ELSE WHILE
%token PLUS MINUS MUL DIV
%token ASSIGN
%token EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%token LEFT_PAREN RIGHT_PAREN LEFT_BRACE RIGHT_BRACE
%token <ival> NUMBER       <- NUMBER holds int value
%token <sval> IDENTIFIER   <- IDENTIFIER holds string value
```

---

## Section 2 — Grammar Rules

Rules follow this format:
```
rule_name:
    pattern1
    | pattern2
;
```

### Program Rule
```
program:
    statement_list
;
```
A program is a list of statements.

### Statement List Rule
```
statement_list:
    statement_list statement
    | statement
;
```
A statement list is one or more statements.

### Statement Rule
```
statement:
    SET IDENTIFIER ASSIGN expr
    | PRINT IDENTIFIER
;
```
A statement is either:
- set x = 10  (variable assignment)
- print x     (print variable)

### Expression Rule
```
expr:
    expr PLUS expr
    | expr MINUS expr
    | expr MUL expr
    | expr DIV expr
    | NUMBER
    | IDENTIFIER
;
```
An expression is a number, variable, or math operation.

---

## Section 3 — yyerror()

Called when Parser finds invalid grammar.

```c
void yyerror(const char *s) {
    printf("Error: %s\n", s);
}
```

Example:
```
input  ->  "set = 10 x"
Parser ->  grammar does not match!
           yyerror() called
output ->  Error: syntax error
```

---

## How Parser Works Step by Step

```
Input -> "set x = 10"

Step 1: Get token SET
        start matching statement rule
        SET matches first part ✅

Step 2: Get token ID(x)
        IDENTIFIER matches second part ✅

Step 3: Get token ASSIGN
        ASSIGN matches third part ✅

Step 4: Get token NUMBER(10)
        expr -> NUMBER matches ✅

Step 5: statement rule fully matched!
        valid statement ✅
```

---

## parser.tab.h — What is it?

When you run bison, it generates two files:
```
parser.tab.c   ->  parser C code
parser.tab.h   ->  token definitions (header file)
```

parser.tab.h contains:
```c
#define SET    258
#define PRINT  259
#define IF     260
...
```

This is why lexer.l needs to include it!
```c
%{
#include "parser.tab.h"   <- tokens defined here
%}
```

---

## Build Commands

```bash
bison -d src/parser.y      ->  generates parser.tab.c and parser.tab.h
gcc parser.tab.c -o parser ->  compile parser
make                       ->  build full project
```

---

## Common Errors

```
Error                        Fix
──────────────────────────────────────────────────
shift/reduce conflict        check grammar rules order
reduce/reduce conflict       remove ambiguous rules
syntax error                 input does not match grammar
yylex undeclared             add int yylex(); declaration
```

---

## Difference Between Lexer and Parser

```
Lexer                        Parser
─────────────────────────────────────────────
reads characters             reads tokens
produces tokens              produces AST
uses Flex                    uses Bison
lexer.l                      parser.y
lex.yy.c generated           parser.tab.c generated
does not check grammar       checks grammar
```