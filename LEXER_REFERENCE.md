# ShiftLang Lexer Reference Guide
# Use this file as a reference to write lexer.l yourself

## lexer.l Structure

```
%{
   /* Section 1: C headers */
%}

%%
   /* Section 2: Rules (Pattern -> Action) */
%%

/* Section 3: Functions */
```

---

## Section 1 — Headers
Include required C header files here

```c
%{
#include <stdio.h>
%}
```

---

## Section 2 — Rules
Write what to do when a pattern is matched

### Whitespace (must be ignored)
```
Pattern           Action
[ \t\r\n]+   ->   { /* skip */ }
```
Meaning: ignore space, tab, and newline characters

### Keywords
```
Pattern    Action
"set"   ->  { printf("TOKEN: SET\n"); }
"print" ->  { printf("TOKEN: PRINT\n"); }
"if"    ->  { printf("TOKEN: IF\n"); }
"else"  ->  { printf("TOKEN: ELSE\n"); }
"while" ->  { printf("TOKEN: WHILE\n"); }
```
Meaning: when exact word is matched, print the token

### Operators
```
Pattern  Action
"="   ->  { printf("TOKEN: ASSIGN\n"); }
"+"   ->  { printf("TOKEN: PLUS\n"); }
"-"   ->  { printf("TOKEN: MINUS\n"); }
"*"   ->  { printf("TOKEN: MUL\n"); }
"/"   ->  { printf("TOKEN: DIV\n"); }
">"   ->  { printf("TOKEN: GT\n"); }
"<"   ->  { printf("TOKEN: LT\n"); }
"=="  ->  { printf("TOKEN: EQ\n"); }
```

### Symbols
```
Pattern  Action
"("   ->  { printf("TOKEN: LPAREN\n"); }
")"   ->  { printf("TOKEN: RPAREN\n"); }
"{"   ->  { printf("TOKEN: LBRACE\n"); }
"}"   ->  { printf("TOKEN: RBRACE\n"); }
```

### Number (any integer)
```
Pattern    Action
[0-9]+  ->  { printf("TOKEN: NUMBER(%s)\n", yytext); }
```
Meaning: one or more digits -> NUMBER token

### Identifier (variable name)
```
Pattern                  Action
[a-zA-Z_][a-zA-Z0-9_]*  { printf("TOKEN: ID(%s)\n", yytext); }
```
Meaning: starts with letter or _, followed by letters/digits/_

### Unknown (unrecognized character)
```
Pattern  Action
.     ->  { printf("Unknown: %s\n", yytext); }
```
Meaning: if nothing above matched, print unknown

---

## Section 3 — yywrap Function
```c
int yywrap() {
    return 1;
}
```
Meaning: stop when end of file is reached

---

## Complete Template (blank — fill it yourself)

```c
%{
#include <stdio.h>
%}

%%

/* Whitespace */
[ \t\r\n]+   { _____ }

/* Keywords */
"set"        { _____ }
"print"      { _____ }
"if"         { _____ }
"else"       { _____ }
"while"      { _____ }

/* Operators */
"="          { _____ }
"+"          { _____ }
"-"          { _____ }
"*"          { _____ }
"/"          { _____ }
">"          { _____ }
"<"          { _____ }
"=="         { _____ }

/* Symbols */
"("          { _____ }
")"          { _____ }
"{"          { _____ }
"}"          { _____ }

/* Number */
[0-9]+       { _____ }

/* Identifier */
[a-zA-Z_][a-zA-Z0-9_]*  { _____ }

/* Unknown */
.            { _____ }

%%

int yywrap() {
    return 1;
}
```

---

## What is yytext?
```
yytext = Flex built-in variable
         holds the matched word or character

Example:
input  -> "set"
yytext  = "set"

input  -> "123"
yytext  = "123"
```

---

## Regex Quick Reference
```
[0-9]        ->  any single digit
[0-9]+       ->  one or more digits
[a-zA-Z]     ->  any single letter
[a-zA-Z_]    ->  letter or underscore
+            ->  one or more
*            ->  zero or more
.            ->  any single character
```