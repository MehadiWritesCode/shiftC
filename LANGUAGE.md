# ShiftLang — Language Reference

## Keywords
| Token      | Keyword | Example          |
|------------|---------|------------------|
| SET(int)   | set     | set x = 10       |
| PRINT      | print   | print x          |
| IF         | if      | if (x > 5)       |
| ELSE       | else    | else { }         |
| WHILE      | while   | while (x > 0)    |

## Operators
| Token  | Symbol | Example   |
|--------|--------|-----------|
| ASSIGN | =      | x = 10    |
| PLUS   | +      | x + 5     |
| MINUS  | -      | x - 5     |
| MUL    | *      | x * 5     |
| DIV    | /      | x / 5     |
| GT     | >      | x > 5     |
| LT     | <      | x < 5     |
| EQ     | ==     | x == 5    |

## Symbols
| Token   | Symbol | Use            |
|---------|--------|----------------|
| LPAREN  | (      | if (           |
| RPAREN  | )      | )              |
| LBRACE  | {      | block start    |
| RBRACE  | }      | block end      |

## Types
| Token      | Example | Meaning        |
|------------|---------|----------------|
| NUMBER     | 10, 25  | any numbers    |
| IDENTIFIER | x, y    | variable name  |

## Example Program
set x = 10
set y = 5
if (x > y) {
    print x
}
while (x > 0) {
    print x
    set x = x - 1
}