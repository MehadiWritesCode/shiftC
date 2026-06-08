CC = gcc
FLEX = flex
BISON = bison
TARGET = shiftc

all: $(TARGET)

$(TARGET): src/lex.yy.c src/parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c
	$(CC) -o $(TARGET) src/lex.yy.c src/parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c -lfl

src/lex.yy.c: src/lexer.l src/parser.tab.h
	$(FLEX) -o src/lex.yy.c src/lexer.l

src/parser.tab.c src/parser.tab.h: src/parser.y
	$(BISON) -d -o src/parser.tab.c src/parser.y

clean:
	rm -f src/lex.yy.c src/parser.tab.c src/parser.tab.h src/*.o $(TARGET)

run: $(TARGET)
	./$(TARGET) tests/hello.sc