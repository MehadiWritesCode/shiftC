CC = gcc
FLEX = flex
BISON = bison
TARGET = shiftc

all: $(TARGET)

$(TARGET): lex.yy.c parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c
	$(CC) -o $(TARGET) lex.yy.c parser.tab.c src/ast.c src/ir.c src/mutate.c src/codegen.c src/main.c -lfl

lex.yy.c: src/lexer.l
	$(FLEX) src/lexer.l

parser.tab.c: src/parser.y
	$(BISON) -d src/parser.y

clean:
	rm -f lex.yy.c parser.tab.c parser.tab.h *.o $(TARGET)

run: $(TARGET)
	./$(TARGET) tests/hello.sc