# Lexer — Theory & Notes

## What is a Lexer?
A lexer reads source code character by character
and groups them into meaningful units called tokens.

```
Input  →  "set x = 10"
Output →  [SET] [ID:x] [ASSIGN] [NUMBER:10]
```

---

## What is Flex?
Flex is a Lexer Generator tool.
You give it rules, it generates a lexer (in C) automatically.

```
You write  →  lexer.l   (rules)
Flex runs  →  lex.yy.c  (generated C code)
GCC builds →  lexer ready!
```

---

## lexer.l File Structure

```
%{
   Section 1: C headers and declarations
%}

%%
   Section 2: Rules (Pattern -> Action)
%%

Section 3: Supporting functions
```

---

## Section 1 — %{ %}
Anything inside %{ %} is treated as raw C code by Flex.
Use it to include headers.

```c
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
%}
```

---

## Section 2 — %% %%
Everything between the two %% markers is a rule.
Each rule has a Pattern and an Action.

```
Pattern   Action
"set"  -> { printf("TOKEN: SET\n"); }
```

- First %%  = rules start here
- Second %% = rules end here

---

## Section 3 — yywrap()
Called when Flex reaches end of input file.
Returning 1 means stop processing.

```c
int yywrap() {
    return 1;
}
```

---

## What is yytext?
yytext is a built-in Flex variable.
It holds the exact text that was matched by a rule.

```
Input  -> "set"
yytext  = "set"

Input  -> "123"
yytext  = "123"

Input  -> "myVar"
yytext  = "myVar"
```

---

## ShiftLang Token List

### Keywords
| Token | Pattern | Example |
|-------|---------|---------|
| SET   | "set"   | set x = 10 |
| PRINT | "print" | print x |
| IF    | "if"    | if (x > 5) |
| ELSE  | "else"  | else { } |
| WHILE | "while" | while (x > 0) |

### Operators
| Token  | Pattern | Example |
|--------|---------|---------|
| ASSIGN | "="     | x = 10 |
| PLUS   | "+"     | x + 5 |
| MINUS  | "-"     | x - 5 |
| MUL    | "*"     | x * 5 |
| DIV    | "/"     | x / 5 |
| GT     | ">"     | x > 5 |
| LT     | "<"     | x < 5 |
| EQ     | "=="    | x == 5 |

### Symbols
| Token  | Pattern | Use |
|--------|---------|-----|
| LPAREN | "("     | if ( |
| RPAREN | ")"     | ) |
| LBRACE | "{"     | block start |
| RBRACE | "}"     | block end |

### Value Types
| Token      | Pattern                | Example |
|------------|------------------------|---------|
| NUMBER     | [0-9]+                 | 10, 25, 100 |
| IDENTIFIER | [a-zA-Z_][a-zA-Z0-9_]* | x, y, myVar |

---

## Regex Quick Reference

```
[0-9]        ->  any single digit
[0-9]+       ->  one or more digits
[a-z]        ->  any single lowercase letter
[a-zA-Z]     ->  any single letter
[a-zA-Z_]    ->  letter or underscore
[a-zA-Z0-9_] ->  letter, digit, or underscore
+            ->  one or more
*            ->  zero or more
.            ->  any single character
[ \t\r\n]    ->  whitespace characters
```

---

## Rule Priority in Flex

```
1. Longest match wins
   "==" matched before "=" 
   because it is longer

2. First rule wins on tie
   keywords must come before identifiers
   "set" rule before [a-zA-Z]+ rule
```

---

## How to Build

```bash
flex src/lexer.l
gcc lex.yy.c -lfl -o lexer
./lexer < tests/hello.sc
```

---

## Common Errors

```
Error                        Fix
────────────────────────────────────────────
undefined reference to main  add main() in lexer or use parser
warning: implicit yywrap     add int yywrap() { return 1; }
rule cannot be matched       check rule order, longer match first
```