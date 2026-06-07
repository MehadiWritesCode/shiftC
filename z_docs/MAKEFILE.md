# Makefile — Theory & Notes

## What is a Makefile?
A Makefile is a build automation file.
Instead of typing 10 commands every time,
you just type "make" and everything builds automatically.

```
Without Makefile              With Makefile
────────────────────────────────────────────
flex src/lexer.l              make
bison -d src/parser.y
gcc -c lex.yy.c
gcc -c parser.tab.c
gcc -c src/ast.c
gcc -c src/main.c
gcc lex.yy.o ... -o shiftc
```

---

## Makefile Structure

```makefile
VARIABLE = value

target: dependencies
	command
```

> IMPORTANT: commands must use TAB, not spaces!

---

## ShiftC Makefile Explained

```makefile
CC = gcc          # compiler to use
FLEX = flex       # flex tool
BISON = bison     # bison tool
TARGET = shiftc   # final binary name
```

### all target
```makefile
all: $(TARGET)
```
- Default target, runs when you type "make"
- Builds the final binary

### shiftc target
```makefile
$(TARGET): lex.yy.c parser.tab.c src/ast.c ...
	$(CC) -o $(TARGET) lex.yy.c parser.tab.c ...
```
- Depends on all .c files
- Links everything into final binary

### lex.yy.c target
```makefile
lex.yy.c: src/lexer.l
	$(FLEX) src/lexer.l
```
- Runs flex on lexer.l
- Generates lex.yy.c automatically

### parser.tab.c target
```makefile
parser.tab.c: src/parser.y
	$(BISON) -d src/parser.y
```
- Runs bison on parser.y
- Generates parser.tab.c and parser.tab.h

### clean target
```makefile
clean:
	rm -f lex.yy.c parser.tab.c parser.tab.h *.o $(TARGET)
```
- Deletes all generated files
- Use when you want a fresh build

### run target
```makefile
run: $(TARGET)
	./$(TARGET) tests/hello.sc
```
- Builds and runs the compiler on hello.sc

---

## Commands

```bash
make          ->  build everything
make clean    ->  delete generated files
make run      ->  build and run on hello.sc
```

---

## Build Flow

```
make
  |
  |-> flex src/lexer.l        ->  lex.yy.c
  |-> bison -d src/parser.y   ->  parser.tab.c
  |                               parser.tab.h
  |-> gcc compile all .c files -> *.o files
  |-> gcc link all *.o files   -> shiftc
  
./shiftc tests/hello.sc
```

---

## Variables in Makefile

```makefile
$(CC)      ->  expands to "gcc"
$(FLEX)    ->  expands to "flex"
$(BISON)   ->  expands to "bison"
$(TARGET)  ->  expands to "shiftc"
```

---

## Common Errors

```
Error                          Fix
────────────────────────────────────────────────
missing separator              use TAB not spaces
No rule to make target         check file path
undefined reference            check all .c files listed
lex.yy.c not found             run flex first or run make
```

---

## Important Rule

```
TAB   ->  correct   (Makefile works)
Space ->  wrong     (Makefile breaks!)
```