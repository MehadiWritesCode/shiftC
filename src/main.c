// src/main.c
#include<stdio.h>

extern int yyparse(); /* Parser start function, defined in parser.tab.c by Bison */
extern FILE *yyin; /* Lexer input file variable, defined in lex.yy.c by Flex */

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
    } else {
        printf("Parsing failed.\n");
    }

    return result;
}