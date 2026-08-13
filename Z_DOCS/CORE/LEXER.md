# Lexer (`src/lexer.l`)

## What this file does
The lexer reads the raw text of a `.sc` file, character by character,
and turns it into a stream of **tokens**. A token is a small labeled
piece of code, like `SET`, `IDENTIFIER`, `NUMBER`, `PLUS`. The parser
(`parser.y`) then reads these tokens, not the raw text.

Built using **Flex**.

## How it works
Each rule in `lexer.l` has two parts:
```
pattern   { action }
```
When the lexer sees text matching `pattern`, it runs `action`, usually
`return SOME_TOKEN;` so the parser knows what it just saw.

## What gets skipped (never reaches the parser)
```
[ \t\r\n]+     -> whitespace, ignored
"//"[^\n]*     -> single-line comment, ignored
"/*"[^*]*"*/"  -> multi-line comment, ignored
```

## Keywords
```
"set"       -> SET
"print"     -> PRINT
"if"        -> IF
"else"      -> ELSE
"while"     -> WHILE
"for"       -> FOR
"input"     -> INPUT
"break"     -> BREAK
"continue"  -> CONTINUE
```

## Operators
```
"=="  -> EQUAL           "!="  -> NOT_EQUAL
">="  -> GREATER_EQUAL    "<="  -> LESS_EQUAL
">"   -> GREATER          "<"   -> LESS
"++"  -> INCREMENT        "--"  -> DECREMENT
"&&"  -> AND               "||"  -> OR
"!"   -> NOT
"+" "-" "*" "/" "%"        -> PLUS MINUS MUL DIV MOD
"="                         -> ASSIGN
```

## Symbols
```
"(" ")" "{" "}" ";"   -> LEFT_PAREN RIGHT_PAREN LEFT_BRACE RIGHT_BRACE SEMI
```

## Literals
```
\"([^\"]*)\"              -> STRING
                              Strips the quotes and copies the text
                              inside using strdup().

[0-9]+                     -> NUMBER
                              Converted to an int with atoi().

[a-zA-Z_][a-zA-Z0-9_]*     -> IDENTIFIER
                              Any variable/name that is not a keyword.
                              Copied with strdup() so the string survives
                              after the lexer moves on.
```

## Order matters
Flex tries rules in the order they appear and, for ties, picks the
**longest match**. This is why keywords like `"if"` are listed before
the generic `IDENTIFIER` rule — otherwise `if` would just become an
identifier named `if`. Flex's built-in longest-match rule handles this
correctly here since keyword patterns are exact strings.

## Unknown characters
```
.  { ... print a lexical error and continue ... }
```
Anything not matched by any rule above (like `@`, `#`, `$`) triggers a
formatted error message telling the user what character was invalid,
its character code, and a list of valid characters. This does **not**
stop the lexer — it will keep scanning.

## `yywrap()`
```c
int yywrap() {
    return 1;
}
```
Tells Flex there is only one input file and to stop after it's fully
read (returns `1` = "no more files").

## Where tokens go
Numeric and string tokens are stored into `yylval` (a union defined in
`parser.y`) so the parser can grab the actual value, not just the token
type:
```c
yylval.name   = ...   // for STRING and IDENTIFIER
yylval.number = ...   // for NUMBER
```

## Related files
- `parser.y` — consumes the tokens this file produces, and defines the
  token names (`SET`, `PLUS`, etc.) and the `%union` used for `yylval`.
- `SYNTAX.md` — human-readable version of the same rules.