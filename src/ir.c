// src/ir.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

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
        fprintf(stderr, "Error: memory allocation failed\n");
        exit(1);
    }
}

int get_variable(char *name){
    for (int i = 0 ; i < symbol_count ;i++){
        if (strcmp(symbols[i].name, name) == 0) {
            return symbols[i].value;
        }
    }
    fprintf(stderr, "Error: variable '%s' not found\n", name);
    exit(1);

}

void set_variable(char *name, int value){
    for (int i = 0; i < symbol_count; i++) {
        if (strcmp(symbols[i].name, name) == 0) {
            symbols[i].value = value;
            return;
        }
    }

    if(symbol_count >= symbol_capacity){
        symbol_capacity *=2;
        symbols = realloc(symbols, sizeof(Symbol) * symbol_capacity);
        if(!symbols){
            fprintf(stderr, "Error: memory reallocation failed\n");
            exit(1);
        }
    }

    symbols[symbol_count].name = strdup(name);
    symbols[symbol_count].value = value;
    symbol_count++;
}

int eval_expr(ASTNode *node){
    if(!node) return 0;

    switch(node -> type){

        case NODE_NUMBER: return node -> data.number.value;
        case NODE_STRING: return 0;
        case NODE_IDENTIFIER: return get_variable(node -> data.identifier.name);
        case NODE_BINOP:{

            int left = eval_expr(node->data.binop.left);
            int right = eval_expr(node->data.binop.right);

            switch (node->data.binop.op){

                case OP_PLUS: return left + right;
                case OP_MINUS: return left - right;
                case OP_MUL: return left * right;

                case OP_DIV:
                  if(right == 0 ){
                    fprintf(stderr, "Error: division by zero\n");
                    exit(1);
                  }

                  return left/right;

                case OP_MOD: return left % right;

                case OP_EQUAL: return left == right;
                case OP_NOT_EQUAL: return left != right;
                case OP_GREATER: return left > right;
                case OP_LESS: return left < right;
                case OP_GREATER_EQUAL: return left >= right;
                case OP_LESS_EQUAL: return left <= right;

                case OP_AND: return left && right;            
                case OP_OR: return left || right;             
                case OP_NOT: return !right;
                default: return 0;
            }
        }

        default: return 0;
    }
    
}

void execute_statement(ASTNode *node);
void execute_statement_list(ASTNode *node);

void execute_statement(ASTNode *node){
     
    if (!node) return;

    switch(node -> type){

        case NODE_ASSIGN: {

            int value = eval_expr(node -> data.assign.expr);
            set_variable(node -> data.assign.name ,value);
            break;
        }


        case NODE_PRINT_EXPR: {          
            ASTNode *expr = node->data.print_expr.expr;
            
            if (expr->type == NODE_STRING) {
                /* String literal print */
                printf("%s\n", expr->data.string.value);
            } else {
                /* Expression evaluate print */
                int value = eval_expr(expr);
                printf("%d\n", value);
            }
            break;
        }

        case NODE_IF:{

            int cond = eval_expr(node->data.if_stmt.cond);
            if (cond) {
                execute_statement_list(node->data.if_stmt.then_body);
            } else if (node->data.if_stmt.else_body) {
                execute_statement_list(node->data.if_stmt.else_body);
            }
            break;
        }

        case NODE_WHILE:{

            while (eval_expr(node->data.while_stmt.cond)) {
                execute_statement_list(node->data.while_stmt.body);
            }
            break;
        }

        case NODE_FOR:{                                    
            if (node->data.for_stmt.init) {
                execute_statement(node->data.for_stmt.init);
            }
            
            while (eval_expr(node->data.for_stmt.cond)) {
                execute_statement_list(node->data.for_stmt.body);
                
                if (node->data.for_stmt.update) {
                    execute_statement(node->data.for_stmt.update);
                }
            }
            break;
        }

        default: break;

    }
}


void execute_statement_list(ASTNode *node){

    if(!node) return;

    if(node -> type == NODE_STATEMENT_LIST){
        execute_statement(node->data.statement_list.statement);
        execute_statement_list(node->data.statement_list.next);
    }else{
        execute_statement(node);
    }
}

void cleanup_symbol_table() {
    for (int i = 0; i < symbol_count; i++) {
        free(symbols[i].name);
    }
    free(symbols);
}

void interpret(ASTNode *root){
     init_symbol_table();
     if(!root) return;
     execute_statement_list(root);

     cleanup_symbol_table();
}