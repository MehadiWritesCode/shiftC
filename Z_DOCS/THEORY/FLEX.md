# Flex — Theory & Notes

## What is Flex?
Flex (Fast Lexical Analyzer) is a tool that generates
a lexer (tokenizer) automatically from rules you write.

```
You write rules  ->  lexer.l
Flex generates   ->  lex.yy.c (C code)
GCC compiles     ->  lexer ready!
```

---

## How to Run Flex

```bash
flex src/lexer.l       ->  generates lex.yy.c
gcc lex.yy.c -lfl      ->  compiles lexer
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

Anything inside %{ %} is treated as raw C code.

```c
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
%}
```

---

## Section 2 — Rules

Each rule has a Pattern and an Action.

```
Pattern        Action
"set"       -> { return SET; }
[0-9]+      -> { return NUMBER; }
[ \t\r\n]+  -> { /* skip */ }
```

### Rule Priority
```
1. Longest match wins
   input "==" -> matches "==" not "=" twice

2. First rule wins on tie
   keywords must come BEFORE identifiers
   "set" rule before [a-zA-Z]+ rule
   otherwise "set" would match as IDENTIFIER!
```

---

## Section 3 — yywrap()

```c
int yywrap() {
    return 1;
}
```

Called when Flex reaches end of input.
- return 1 = stop, no more files
- return 0 = continue, more files exist

Always use return 1 for ShiftC.

---

## Built-in Flex Variables

### yytext
Holds the exact matched text.

```
input  -> "set"
yytext  = "set"

input  -> "123"
yytext  = "123"

input  -> "myVar"
yytext  = "myVar"
```

### yylval
Holds the token value to pass to Parser.

```c
yylval.ival = atoi(yytext);   ->  store integer value
yylval.sval = strdup(yytext); ->  store string value
```

### yyleng
Holds the length of matched text.

```
input  -> "hello"
yyleng  = 5
```

---

## yylval in Detail

### .ival — for Numbers
```c
[0-9]+  {
    yylval.ival = atoi(yytext);
    return NUMBER;
}
```
- atoi() converts string "123" to integer 123
- stored in yylval.ival
- Parser receives NUMBER token with value 123

### .sval — for Identifiers
```c
[a-zA-Z_][a-zA-Z0-9_]*  {
    yylval.sval = strdup(yytext);
    return IDENTIFIER;
}
```
- strdup() makes a copy of the matched string
- stored in yylval.sval
- Parser receives IDENTIFIER token with name "myVar"

---

## strdup() — Why Needed?

```
yytext is overwritten after each match!

Without strdup:
  match "hello"  ->  yytext = "hello"
  match "world"  ->  yytext = "world"  (hello is gone!)

With strdup:
  match "hello"  ->  copy saved in memory
                     safe to use later
```

---

## Regex Quick Reference

```
"set"        ->  exact match for "set"
[0-9]        ->  any single digit (0,1,2...9)
[0-9]+       ->  one or more digits
[a-z]        ->  any single lowercase letter
[A-Z]        ->  any single uppercase letter
[a-zA-Z]     ->  any single letter
[a-zA-Z_]    ->  letter or underscore
[a-zA-Z0-9_] ->  letter, digit, or underscore
+            ->  one or more times
*            ->  zero or more times
?            ->  zero or one time
.            ->  any single character except newline
[ \t\r\n]    ->  whitespace characters
```

---

## Whitespace Rule

```c
[ \t\r\n]+  { /* skip whitespace */ }
```

```
(space)  ->  regular space
\t       ->  tab character
\r       ->  carriage return (Windows newline)
\n       ->  newline (Enter key)
+        ->  one or more of above
```

---

## ShiftC Token List

```
Keywords    ->  SET PRINT IF ELSE WHILE
Operators   ->  ASSIGN PLUS MINUS MUL DIV
                GREATER LESS EQUAL
                GREATER_EQUAL LESS_EQUAL
Symbols     ->  LPAREN RPAREN LBRACE RBRACE
Types       ->  NUMBER IDENTIFIER
```

---

## Common Errors

```
Error                           Fix
──────────────────────────────────────────────────
rule cannot be matched          check rule order
                                longest pattern first
identifier matches keyword      put keywords before
                                identifier rule
warning: implicit yywrap        add yywrap() function
undefined reference to yylex    include lex.yy.c in build
memory leak                     free strdup() strings later
```

---

## Build Commands

```bash
flex src/lexer.l                ->  generate lex.yy.c
gcc lex.yy.c -lfl -o lexer      ->  compile standalone
./lexer < tests/hello.sc        ->  test with input file
make                            ->  build full project
```

---

# Flex — Examples & Explanations

## How ShiftC Lexer Processes Input

Given this ShiftLang input:
```
set x = 10
```

The lexer processes it like this:
```
"set" -> SET token                      (keyword rule matched)
" "   -> skip                           (whitespace rule)
"x"   -> strdup("x"), IDENTIFIER token  (identifier rule)
" "   -> skip                           (whitespace rule)
"="   -> ASSIGN token                   (operator rule)
" "   -> skip                           (whitespace rule)
"10"  -> atoi("10")=10, NUMBER token    (number rule)
EOF   -> yywrap() called -> return 1 -> stop
```

---

## 1. yywrap() — What Happens at End of File

```
Reading hello.sc:

set x = 10    <- Flex reads this
set y = 5     <- Flex reads this
print x       <- Flex reads this
              <- End of file reached!
                 yywrap() is called
                 return 1 -> "done, stop reading" ✅
```

Rule:
```c
int yywrap() {
    return 1;   // always return 1 for ShiftC
}
```

---

## 2. yylval.ival — How Number Value Reaches Parser

```
Input -> "set x = 10"

Lexer sees "10"
      |
      v
yytext = "10"          <- matched text (string)
atoi("10") = 10        <- convert string to integer
yylval.ival = 10       <- store integer for Parser
      |
      v
Parser receives -> NUMBER token with value 10 ✅
```

Code:
```c
[0-9]+  {
    yylval.ival = atoi(yytext);
    return NUMBER;
}
```

---

## 3. yylval.sval — How String Value Reaches Parser

```
Input -> "set x = 10"

Lexer sees "x"
      |
      v
yytext = "x"             <- matched text
strdup("x") = "x"        <- make a copy in memory
yylval.sval = "x"        <- store string for Parser
      |
      v
Parser receives -> IDENTIFIER token with name "x" ✅
```

Code:
```c
[a-zA-Z_][a-zA-Z0-9_]*  {
    yylval.sval = strdup(yytext);
    return IDENTIFIER;
}
```

---

## 4. strdup() — Why We Need a Copy

```
Input -> "set x = 10"

Step 1: Lexer sees "x"
        yytext = "x"

Step 2: Lexer moves to next token "="
        yytext = "="     <- "x" is gone from yytext!

Step 3: Without strdup()
        yylval.sval points to garbage memory ❌
        Parser gets wrong value!

Step 4: With strdup()
        "x" is safely copied to new memory location ✅
        Parser gets correct value "x"
        Memory stays safe until we free it later
```

Summary:
```
yytext     -> temporary, gets overwritten every match
strdup()   -> makes a permanent copy in memory
```

---

## 5. Rule Priority — Which Rule Wins

### Rule 1: First Rule Wins on Same Length Match
```
Input -> "set"

Rule A: "set"               { return SET; }
Rule B: [a-zA-Z_][a-zA-Z]*  { return IDENTIFIER; }

Both can match "set"!
But Rule A is written first -> SET token wins ✅

If Rule B was written first:
"set" would become IDENTIFIER token ❌

Conclusion: Always write keywords BEFORE identifier rule!
```

### Rule 2: Longest Match Wins
```
Input -> "=="

Rule A: "=="  { return EQUAL; }
Rule B: "="   { return ASSIGN; }

"==" is longer than "=" -> EQUAL token wins ✅
Even if Rule B was written first, longest match wins!

Conclusion: Always write ">=" and "<=" BEFORE ">" and "<"
```

### ShiftC Rule Order (Correct)
```c
%%

[ \t\r\n]+   { /* skip whitespace */ }   // whitespace first

"set"        { return SET; }             // keywords before
"print"      { return PRINT; }           // identifiers!
"if"         { return IF; }
"else"       { return ELSE; }
"while"      { return WHILE; }

"=="         { return EQUAL; }           // longer operators
">="         { return GREATER_EQUAL; }   // before shorter
"<="         { return LESS_EQUAL; }      // ones!
">"          { return GREATER; }
"<"          { return LESS; }
"="          { return ASSIGN; }

"+"          { return PLUS; }
"-"          { return MINUS; }
"*"          { return MUL; }
"/"          { return DIV; }

"("          { return LPAREN; }
")"          { return RPAREN; }
"{"          { return LBRACE; }
"}"          { return RBRACE; }

[0-9]+       { yylval.ival = atoi(yytext); return NUMBER; }

[a-zA-Z_][a-zA-Z0-9_]*  { yylval.sval = strdup(yytext); return IDENTIFIER; }

.            { printf("Unknown: %s\n", yytext); }

%%
```

---

## Full Example — hello.sc Processing

Input file:
```
set x = 10
set y = 5
if (x > y) {
    print x
}
```

Token output:
```
SET
IDENTIFIER(x)
ASSIGN
NUMBER(10)
SET
IDENTIFIER(y)
ASSIGN
NUMBER(5)
IF
LPAREN
IDENTIFIER(x)
GREATER
IDENTIFIER(y)
RPAREN
LBRACE
PRINT
IDENTIFIER(x)
RBRACE
EOF -> yywrap() -> stop
```

---

## Related files
- `LEXER.md` — how ShiftC's actual `src/lexer.l` implements these ideas.
- `BISON.md` — the next stage, which consumes the tokens Flex produces.