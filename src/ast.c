#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

static ASTNode *new_node(NodeType type){
    ASTNode *node = malloc(sizeof(ASTNode));
    if(!node){
        fprintf(stderr,"AST Error: memory allocation failed\n");
        exit(1);
    }
    node->type = type;
    return node;
}

ASTNode *create_number_node(int value){
    ASTNode *node = new_node(NODE_NUMBER);
    node-> data.number.value = value;
    return node;
}

ASTNode *create_identifier_node(char *name){
    ASTNode *node = new_node(NODE_IDENTIFIER);
    node -> data.identifier.name = strdup(name);
    return node;
}

ASTNode *create_binop_node(BinOpType op, ASTNode *left, ASTNode *right){
    ASTNode *node = new_node(NODE_BINOP);
    node->data.binop.op = op;
    node->data.binop.left = left;
    node->data.binop.right = right;
    return node;
}

ASTNode *create_assign_node(char *name, ASTNode *expr) {
    ASTNode *node = new_node(NODE_ASSIGN);
    node->data.assign.name = strdup(name);
    node->data.assign.expr = expr;
    return node;
}

ASTNode *create_input_node(char *name){      
    ASTNode *node = new_node(NODE_INPUT);
    node->data.input.name = strdup(name);
    return node;
}


ASTNode *create_break_node(){      
    ASTNode *node = new_node(NODE_BREAK);
    return node;
}

ASTNode *create_continue_node(){   
    ASTNode *node = new_node(NODE_CONTINUE);
    return node;
}


ASTNode *create_if_node(ASTNode *cond, ASTNode *then_body, ASTNode *else_body) {
    ASTNode *node = new_node(NODE_IF);
    node->data.if_stmt.cond = cond;
    node->data.if_stmt.then_body = then_body;
    node->data.if_stmt.else_body = else_body;
    return node;
}

ASTNode *create_while_node(ASTNode *cond, ASTNode *body) {
    ASTNode *node = new_node(NODE_WHILE);
    node->data.while_stmt.cond = cond;
    node->data.while_stmt.body = body;
    return node;
}

ASTNode *create_for_node(ASTNode *init, ASTNode *cond, ASTNode *update, ASTNode *body){
    ASTNode *node = new_node(NODE_FOR);
    node->data.for_stmt.init = init;
    node->data.for_stmt.cond = cond;
    node->data.for_stmt.update = update;
    node->data.for_stmt.body = body;
    return node;
}

ASTNode *create_statement_list(ASTNode *statement, ASTNode *next) {
    ASTNode *node = new_node(NODE_STATEMENT_LIST);
    node->data.statement_list.statement = statement;
    node->data.statement_list.next = next;
    return node;
}

ASTNode *create_string_node(char *value) {
    ASTNode *node = new_node(NODE_STRING);
    node -> data.string.value = strdup(value);
    return node;
}

ASTNode *create_print_expr_node(ASTNode *expr) {
    ASTNode *node = new_node(NODE_PRINT_EXPR);
    node -> data.print_expr.expr = expr;
    return node;
}

static void print_indent(int indent) {
    for (int i = 0; i < indent; i++) printf("  ");
}

void print_ast(ASTNode *node, int indent){
    if(!node){
        return;
    }

    switch(node -> type){
        
        case NODE_NUMBER:
        print_indent(indent);
        printf("Number: %d\n", node->data.number.value);
        break;

        case NODE_IDENTIFIER:
            print_indent(indent);
            printf("Identifier: %s\n", node->data.identifier.name);
            break;

        case NODE_BINOP:
            print_indent(indent);
            printf("BinOp:\n");
            print_ast(node->data.binop.left, indent + 1);
            print_indent(indent + 1);
            printf("op: %d\n", node->data.binop.op);
            print_ast(node->data.binop.right, indent + 1);
            break;

        case NODE_ASSIGN:
            print_indent(indent);
            printf("Assign: %s =\n", node->data.assign.name);
            print_ast(node->data.assign.expr, indent + 1);
            break;

        case NODE_BREAK:           
            printf("Break\n");
            break;

        case NODE_CONTINUE:        
            printf("Continue\n");
            break;

        case NODE_IF:
            print_indent(indent);
            printf("If:\n");
            print_ast(node->data.if_stmt.cond, indent + 1);
            print_indent(indent);
            printf("Then:\n");
            print_ast(node->data.if_stmt.then_body, indent + 1);
            if (node->data.if_stmt.else_body) {
                print_indent(indent);
                printf("Else:\n");
                print_ast(node->data.if_stmt.else_body, indent + 1);
            }
            break;

        case NODE_WHILE:
            print_indent(indent);
            printf("While:\n");
            print_ast(node->data.while_stmt.cond, indent + 1);
            print_indent(indent);
            printf("Body:\n");
            print_ast(node->data.while_stmt.body, indent + 1);
            break;

        case NODE_FOR:
            printf("For:\n");
            printf("Init:\n");
            print_ast(node->data.for_stmt.init, indent + 2);
            printf("Condition:\n");
            print_ast(node->data.for_stmt.cond, indent + 2);
            printf("Update:\n");
            print_ast(node->data.for_stmt.update, indent + 2);
            printf("Body:\n");
            print_ast(node->data.for_stmt.body, indent + 2);
            break;

        case NODE_STATEMENT_LIST:
            print_ast(node->data.statement_list.statement, indent);
            print_ast(node->data.statement_list.next, indent);
            break;

        case NODE_STRING:
            print_indent(indent);
            printf("String: \"%s\"\n", node->data.string.value);
            break;

        case NODE_INPUT:               
            printf("Input: %s\n", node->data.input.name);
            break;

        case NODE_PRINT_EXPR:
            print_indent(indent);
            printf("PrintExpr:\n");
            print_ast(node->data.print_expr.expr, indent + 1);
            break;
    }
}