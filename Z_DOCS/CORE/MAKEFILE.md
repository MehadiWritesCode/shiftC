# Build System (`Makefile`)

## What this file does
This `Makefile` builds the `shiftc` binary from the source files, in
the right order: first generate the lexer and parser C code from
`lexer.l`/`parser.y`, then compile everything together into one
executable.

## Variables
```makefile
CC = gcc
FLEX = flex
BISON = bison
TARGET = shiftc
```
These just name the tools and the final binary, so they're easy to
change in one place if you ever need a different compiler or want to
rename the output.

## `all` (default target)
```makefile
all: $(TARGET)
```
Running plain `make` builds `$(TARGET)`, i.e. `shiftc`. This is the
first target in the file, so it's what runs by default.

## `$(TARGET)` — the final build
```makefile
$(TARGET): src/lex.yy.c src/parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c
	$(CC) -o $(TARGET) src/lex.yy.c src/parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c -lfl
```
Compiles every `.c` file straight into one binary in a single `gcc`
call (no separate `.o` object files or linking step). Depends on
`lex.yy.c` and `parser.tab.c` existing first — Make will generate
those automatically using the rules below if they're missing or out
of date.

`-lfl` links the Flex runtime library, which some generated lexer code
relies on (e.g. `yywrap` behavior on certain Flex versions/configs).

## `src/lex.yy.c` — generated lexer
```makefile
src/lex.yy.c: src/lexer.l src/parser.tab.h
	$(FLEX) -o src/lex.yy.c src/lexer.l
```
Runs Flex on `lexer.l` to produce `lex.yy.c`. Depends on
`parser.tab.h` because the lexer `#include`s it (for the token
constants like `SET`, `PLUS`, etc. — see `LEXER.md`), so the parser
must be generated **first**.

## `src/parser.tab.c` / `src/parser.tab.h` — generated parser
```makefile
src/parser.tab.c src/parser.tab.h: src/parser.y
	$(BISON) -d -o src/parser.tab.c src/parser.y
```
Runs Bison on `parser.y`. The `-d` flag tells Bison to also emit the
header file (`parser.tab.h`) containing the token definitions, not
just the `.c` file. Both outputs come from a single Bison invocation.

## `clean`
```makefile
clean:
	rm -f src/lex.yy.c src/parser.tab.c src/parser.tab.h src/*.o $(TARGET)
```
Removes every generated file: the Flex/Bison output, any leftover
object files, and the final binary. Use this to force a full rebuild:
```bash
make clean && make
```

## `run`
```makefile
run: $(TARGET)
	./$(TARGET) tests/hello.sc
```
Builds `shiftc` if needed, then runs it against `tests/hello.sc` as a
quick smoke test.
```bash
make run
```

## Build order, start to finish
```
parser.y  --(bison)-->  parser.tab.c + parser.tab.h
                                            |
lexer.l + parser.tab.h  --(flex)-->  lex.yy.c
                                            |
lex.yy.c + parser.tab.c + ast.c + ir.c + mutate.c + codegen.c + main.c
                                            |
                                       --(gcc)-->  shiftc
```

## Things to know
- There's no `.PHONY` declaration for `all`, `clean`, or `run`. In
  practice this rarely causes problems here since there's no file
  literally named `clean` or `run` in the project, but it's worth
  knowing — if such a file ever appeared, `make clean` or `make run`
  would silently do nothing.
- No object-file caching: every build recompiles all `.c` files in one
  `gcc` command. Fine for a project this size, but full rebuilds get
  slower as the codebase grows since nothing is incremental beyond the
  generated Flex/Bison files.
- No compiler warning flags (e.g. `-Wall`) are set. Adding them can
  help catch bugs early if you're actively developing.

## Related files
- `lexer.l` / `parser.y` — the sources Flex and Bison generate from.
- `REQUIREMENTS.md` — versions of `gcc`, `flex`, `bison`, and `make`
  this project expects.