#include<stdio.h>

extern int yyparse(); /* Parser start function, defined in parser.tab.c by Bison */
extern FILE *yyin; /* Lexer input file variable, defined in lex.yy.c by Flex */

int main(
    int argc,      /* total number of arguments passed from terminal */
    char *argv[]   /* argument values: argv[0]=program, argv[1]=input file */
) {
    
    yyin = fopen (argv[1],"r");
    yyparse();
    fclose(yyin);

    return 0;
}