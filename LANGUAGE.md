# ShiftLang — Language Reference

## Keywords
| Token | Keyword | Example       |
|-------|---------|---------------|
| SET   | set     | set x = 10    |
| PRINT | print   | print x       |
| IF    | if      | if (x > 5)    |
| ELSE  | else    | else { }      |
| WHILE | while   | while (x > 0) |

## Operators
| Token         | Symbol | Example  |
|---------------|--------|----------|
| ASSIGN        | =      | x = 10   |
| PLUS          | +      | x + 5    |
| MINUS         | -      | x - 5    |
| MUL           | *      | x * 5    |
| DIV           | /      | x / 5    |
| GREATER       | >      | x > 5    |
| LESS          | <      | x < 5    |
| EQUAL         | ==     | x == 5   |
| GREATER_EQUAL | >=     | x >= 5   |
| LESS_EQUAL    | <=     | x <= 5   |

## Symbols
| Token  | Symbol | Use         |
|--------|--------|-------------|
| LPAREN | (      | if (        |
| RPAREN | )      | )           |
| LBRACE | {      | block start |
| RBRACE | }      | block end   |

## Types
| Token      | Example | Meaning       |
|------------|---------|---------------|
| NUMBER     | 10, 25  | any number    |
| IDENTIFIER | x, y    | variable name |

## Identifiers
| Rule | Detail |
|------|--------|
| **Starting Character** | Must begin with a letter (a-z, A-Z) or underscore (_) |
| **Following Characters** | Can contain zero or more letters, digits (0-9), or underscores (_) |
| **Special Characters** | Characters like @ # $ % ^ & * ( ) and other special symbols are NOT allowed |
| **Spaces** | Spaces are NOT permitted in identifiers |
| **Leading Digits** | ❌ Cannot start with a digit (0-9) |

### Valid Identifiers
```
x
_count
name
myVariable
_private_var
CONSTANT
var123
_123abc
varName2023
```

### Invalid Identifiers
```
123var        // Starts with digit
my-var        // Contains hyphen (special character)
my var        // Contains space
my$var        // Contains dollar sign (special character)
@name         // Starts with @ (special character)
2ndVar        // Starts with digit
```

## Example Program
```
set x = 10
set y = 5
if (x > y) {
    print x
}
while (x > 0) {
    print x
    set x = x - 1
}
```