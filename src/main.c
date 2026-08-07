// src/main.c
#include<stdio.h>
#include "ast.h" 
#include "ir.h"
#include "codegen.h" 

extern int yyparse();
extern FILE *yyin;
extern ASTNode *root;

int main(
    int argc,
    char *argv[]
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

    int result = yyparse();
    fclose(yyin);

    if (result == 0) {
        printf("Parsing completed successfully.\n");

        printf("\n=== AST Tree ===\n");
        print_ast(root, 0);
        
        printf("\n=== Semantic Analysis ===\n");           
        init_symbol_table();                                
        semantic_check(root);                               
        printf("✅ No semantic errors found!\n");           
        
        printf("\n=== Compiling to C ===\n");
        generate_code(root);
        printf("\n✅ C code generated successfully!\n");
        
        cleanup_symbol_table();                              

    } else {
        printf("Parsing failed.\n");
    }

    return result;
}