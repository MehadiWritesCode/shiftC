// src/main.c
#include<stdio.h>
#include "ast.h" 
#include "ir.h"

extern int yyparse(); /* Parser start function, defined in parser.tab.c by Bison */
extern FILE *yyin; /* Lexer input file variable, defined in lex.yy.c by Flex */
extern ASTNode *root;

int main(
    int argc,      /* total number of arguments passed from terminal */
    char *argv[]   /* argument values: argv[0]=program, argv[1]=input file */
) {

    if (argc < 2) {
        printf("Usage: %s <file.sc>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("Cannot open file");
        return 1;
    }

    int result = yyparse();   /* return value ekhon 'result' e store hocche */
    fclose(yyin);

    if (result == 0) {
        printf("Parsing completed successfully.\n");

        printf("\n=== AST Tree ===\n");
        print_ast(root, 0);
        
        printf("\n=== Program Output ===\n");
        interpret(root);

    } else {
        printf("Parsing failed.\n");
    }

    return result;
}