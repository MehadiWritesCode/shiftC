// src/ir.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

/* Global flags for break/continue */
int break_flag = 0;     
int continue_flag = 0;   

#define RED     "\x1b[31m"
#define YELLOW  "\x1b[33m"
#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"


/* Comprehensive Error Handler */
void print_runtime_error(const char *error_type, const char *message, const char *hint) {
    fprintf(stderr, "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, RED BOLD "❌ RUNTIME ERROR: %s" RESET "\n", error_type);
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, "Message: %s\n", message);
    fprintf(stderr, "Hint:    %s\n\n", hint);
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n\n");
}


// for variable name & value
typedef struct {
    char *name;
    int value;
} Symbol;

/* Dynamic symbol table */
Symbol *symbols = NULL;
int symbol_count = 0;
int symbol_capacity = 10;

void init_symbol_table(){
    symbols = malloc(sizeof(Symbol) * symbol_capacity);
    if (!symbols) {
        print_runtime_error("MEMORY ALLOCATION FAILED", "Cannot allocate memory for symbol table", "System ran out of memory. Try freeing up space and run again.");
        exit(1);
    }
}

int variable_exists(char *name){
    for (int i = 0; i < symbol_count; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}


void declare_variable(char *name){
   if(variable_exists(name)) return;

   if(symbol_count >= symbol_capacity){
    symbol_capacity *= 2;
        symbols = realloc(symbols, sizeof(Symbol) * symbol_capacity);
        if(!symbols){
            print_runtime_error("MEMORY REALLOCATION FAILED", 
                               "Cannot expand symbol table", 
                               "System ran out of memory.");
            exit(1);
        }
   }
   symbols[symbol_count].name = strdup(name);
   symbol_count++;
}

void cleanup_symbol_table() {
    for (int i = 0; i < symbol_count; i++) {
        free(symbols[i].name);
    }
    free(symbols);
}

// SEMANTIC CHECK - Expression Check

void semantic_check_expr(ASTNode *node){
     if(!node) return;

     switch(node -> type){
        case NODE_NUMBER:
        case NODE_STRING: break;


        case NODE_IDENTIFIER: {
            if (!variable_exists(node->data.identifier.name)) {
                char msg[256];
                sprintf(msg, "Variable '%s' used before declaration", 
                        node->data.identifier.name);
                char hint[256];
                sprintf(hint, "Declare it first: set %s = value", 
                        node->data.identifier.name);
                print_runtime_error("UNDECLARED VARIABLE", msg, hint);
                exit(1);
            }
            break;
        }

        case NODE_BINOP: {
            semantic_check_expr(node->data.binop.left);
            semantic_check_expr(node->data.binop.right);

            if (node -> data.binop.op == OP_DIV || node->data.binop.op == OP_MOD){
                ASTNode *right = node -> data.binop.right;

                if(right && right -> type == NODE_NUMBER && right->data.number.value == 0){
                    print_runtime_error("DIVISION BY ZERO", 
                                       "Cannot divide by literal 0", 
                                       "Check your expression - division by zero is undefined.");
                    exit(1);
                }
            }
            break;
        }

        default:
            break;
     }
}

// SEMANTIC CHECK - statement check 
void semantic_check(ASTNode *node){
    if(!node) return;

    switch (node -> type){
        case NODE_ASSIGN: {
            semantic_check_expr(node->data.assign.expr);
            declare_variable(node->data.assign.name);  
            break;
        }

        case NODE_INPUT: {
            declare_variable(node->data.input.name);
            break;
        }

        case NODE_PRINT_EXPR: {
            semantic_check_expr(node->data.print_expr.expr);
            break;
        }

        case NODE_IF: {
            semantic_check_expr(node->data.if_stmt.cond);
            semantic_check(node->data.if_stmt.then_body);

            if (node->data.if_stmt.else_body) {
                semantic_check(node->data.if_stmt.else_body);
            }
            break;
        }

        case NODE_WHILE: {
            semantic_check_expr(node->data.while_stmt.cond);
            semantic_check(node->data.while_stmt.body);
            break;
        }

        case NODE_FOR: {
            if (node->data.for_stmt.init) {
                semantic_check(node->data.for_stmt.init);
            }
            semantic_check_expr(node->data.for_stmt.cond);

            if (node->data.for_stmt.update) {
                semantic_check(node->data.for_stmt.update);
            }

            semantic_check(node->data.for_stmt.body);
            break;
        }

        case NODE_BREAK:
        case NODE_CONTINUE:
            break;

        case NODE_STATEMENT_LIST: {
            semantic_check(node->data.statement_list.statement);
            semantic_check(node->data.statement_list.next);
            break;
        }

        default: break;
    }
}

