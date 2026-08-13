// src/main.c
#include<stdio.h>
#include <stdlib.h>
#include "ast.h" 
#include "ir.h"
#include "codegen.h" 
#include "mutate.h"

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
        printf(">>>>> Parsing completed successfully.\n");

        printf("\n=== AST Tree ===\n");
        print_ast(root, 0);
        
        printf("\n=== Semantic Analysis ===\n");           
        init_symbol_table();                                
        semantic_check(root);                               
        printf(">>>>> No semantic errors found!\n");           
        
        init_mutator();
        
        printf("\n=== Compiling to C ===\n");
        generate_code(root);
        printf("\n>>>>> C code generated successfully!\n");
        
        cleanup_symbol_table();  
        cleanup_mutation_table();
        
        //gcc command------------------------------
        printf("\n=== Building Executable ===\n");
        int compile_status = system("gcc output/output.c -o output/program");

        if (compile_status != 0) {
            fprintf(stderr, "!!!! gcc compilation failed.\n");
            return 1;
        }

        printf(">>>>> Build successful!\n");
        printf("\n=== Program Output ===\n\n");
        // system("./output/program");
        system("konsole -e bash -c './output/program; echo; echo Press Enter to close...; read' &");

    } else {
        printf("!!!! Parsing failed.\n");
    }

    return result;
}