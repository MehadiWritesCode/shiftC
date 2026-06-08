# Makefile — Notes

## What is a Makefile?
A build automation file.
Instead of typing many commands every time, just type "make".

```
Without Makefile        With Makefile
────────────────────────────────────
flex src/lexer.l        make
bison -d src/parser.y
gcc -c lex.yy.c
gcc -c parser.tab.c
gcc -c src/ast.c
gcc lex.yy.o ... -o shiftc
```

---

## Structure

```makefile
VARIABLE = value     <- store a reusable value

target: dependencies <- when this needs to be built
	command          <- run this command (must be TAB!)
```

---

## ShiftC Makefile — Line by Line

```makefile
CC = gcc
```
Store "gcc" in CC. Use $(CC) anywhere to mean gcc.

```makefile
FLEX = flex
```
Store "flex" in FLEX. Use $(FLEX) to run flex.

```makefile
BISON = bison
```
Store "bison" in BISON. Use $(BISON) to run bison.

```makefile
TARGET = shiftc
```
The name of the final compiler binary we are building.

---

## Targets

### all
```makefile
all: $(TARGET)
```
Default target. Runs when you type "make".
Tells make: to build "all", build the TARGET first.

### shiftc (final binary)
```makefile
$(TARGET): src/lex.yy.c src/parser.tab.c src/ast.c ...
	$(CC) -o $(TARGET) src/lex.yy.c src/parser.tab.c ...
```
Depends on all .c files.
When all .c files are ready, GCC links them into one binary called shiftc.
-o means "output file name".
-lfl links the Flex library.

### lex.yy.c
```makefile
src/lex.yy.c: src/lexer.l src/parser.tab.h
	$(FLEX) -o src/lex.yy.c src/lexer.l
```
Depends on lexer.l and parser.tab.h.
Runs Flex on lexer.l and saves output to src/lex.yy.c.
-o means save the output here.

### parser.tab.c and parser.tab.h
```makefile
src/parser.tab.c src/parser.tab.h: src/parser.y
	$(BISON) -d -o src/parser.tab.c src/parser.y
```
Depends on parser.y.
Runs Bison on parser.y.
-d means also generate the .h file.
-o means save parser.tab.c here.

### clean
```makefile
clean:
	rm -f src/lex.yy.c src/parser.tab.c src/parser.tab.h src/*.o $(TARGET)
```
Deletes all generated files.
Use when you want a fresh build.
-f means force delete, no error if file does not exist.

### run
```makefile
run: $(TARGET)
	./$(TARGET) tests/hello.sc
```
Builds the project then runs the compiler on hello.sc.

---

## Commands

```bash
make          ->  build everything
make clean    ->  delete all generated files
make run      ->  build and run on hello.sc
```

---

## Build Flow

```
make
  |
  |-> bison  ->  src/parser.tab.c + src/parser.tab.h
  |-> flex   ->  src/lex.yy.c
  |-> gcc    ->  compile all .c files
  |-> gcc    ->  link everything -> shiftc binary
```

---

## TAB Rule

```
TAB   ->  correct   (Makefile works)
Space ->  WRONG     (Makefile breaks!)
```

Every command line inside a target MUST start with TAB, not spaces.

---

## Common Errors

```
Error                     Fix
──────────────────────────────────────────
missing separator         use TAB not spaces
No rule to make target    check file path is correct
undefined reference       check all .c files are listed
lex.yy.c not found        run make clean then make again
```