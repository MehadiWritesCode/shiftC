#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

FILE *output_file;
int indent_level = 0;

void write_indent(){
    for(int i = 0 ; i < indent_level ; i++)
      fprintf(output_file, "    ");
}

void generate_expr(ASTNode *node);
void generate_statement(ASTNode *node);

void generate_expr(ASTNode *node){
    if(!node) return;

    switch(node -> type){

        case NODE_NUMBER: 
            fprintf(output_file, "%d", node->data.number.value);
            break;

        case NODE_STRING:
            fprintf(output_file, "\"%s\"", node->data.string.value);
            break;
        
        case NODE_IDENTIFIER:
            fprintf(output_file, "%s", node->data.identifier.name);
            break;

        case NODE_BINOP: {

            if (node->data.binop.op == OP_NOT) {
                fprintf(output_file, "(!");              
                generate_expr(node->data.binop.left);    
                fprintf(output_file, ")");
            }
            
            else {

                 fprintf(output_file, "(");
                 generate_expr(node->data.binop.left);
        
                 switch(node->data.binop.op) {
                      case OP_PLUS: fprintf(output_file, " + "); break;
                      case OP_MINUS: fprintf(output_file, " - "); break;
                      case OP_MUL: fprintf(output_file, " * "); break;
                      case OP_DIV: fprintf(output_file, " / "); break;
                      case OP_MOD: fprintf(output_file, " %% "); break;
                      case OP_EQUAL: fprintf(output_file, " == "); break;
                      case OP_NOT_EQUAL: fprintf(output_file, " != "); break;
                      case OP_GREATER: fprintf(output_file, " > "); break;
                      case OP_LESS: fprintf(output_file, " < "); break;
                      case OP_GREATER_EQUAL: fprintf(output_file, " >= "); break;
                      case OP_LESS_EQUAL: fprintf(output_file, " <= "); break;
                      case OP_AND: fprintf(output_file, " && "); break;
                      case OP_OR: fprintf(output_file, " || "); break;
                      default: break;
                }

            generate_expr(node->data.binop.right);
            fprintf(output_file, ")");
            break;
        }

        
        default: break;
    }

}

void generate_statement(ASTNode *node){
    if (!node) return;
    
    switch(node -> type){

        case NODE_ASSIGN: {
            write_indent();
            fprintf(output_file, "int %s = ", node->data.assign.name);
            generate_expr(node->data.assign.expr);
            fprintf(output_file, ";\n");
            break;
        }

        case NODE_PRINT_EXPR: {
            write_indent();
            fprintf(output_file, "printf(\"");

            ASTNode *expr = node->data.print_expr.expr;

            if (expr->type == NODE_STRING) {
                fprintf(output_file, "%s\\n", expr->data.string.value);
                fprintf(output_file, "\");\n");
            } else {
                fprintf(output_file, "%%d\\n\", ");
                generate_expr(expr);
                fprintf(output_file, ");\n");
            }
            break;
        }

        case NODE_INPUT: {
            write_indent();
            fprintf(output_file, "int %s;\n", node->data.input.name);
            write_indent();
            fprintf(output_file, "scanf(\"%%d\", &%s);\n", node->data.input.name);
            break;
        }

        case NODE_IF: {
            fprintf(output_file, "if (");
            generate_expr(node->data.if_stmt.cond);
            fprintf(output_file, ") {\n");
            indent_level++;
            generate_statement(node->data.if_stmt.then_body);
            indent_level--;

            if (node->data.if_stmt.else_body) {
                write_indent();
                fprintf(output_file, "} else {\n");
                indent_level++;
                generate_statement(node->data.if_stmt.else_body);
                indent_level--;
            }

            write_indent();
            fprintf(output_file, "}\n");
            break;
        }

        case NODE_WHILE: {
            write_indent();
            fprintf(output_file, "for (");

            generate_expr(node->data.while_stmt.cond);
            fprintf(output_file, ") {\n");
            indent_level++;

            generate_statement(node->data.while_stmt.body);
            indent_level--;
            write_indent();
            fprintf(output_file, "}\n");
            break;
        }

        case NODE_FOR:{
            write_indent();
            fprintf(output_file, "for (");

            if(node -> for_stmt.init){
                ASTNode *init = node->data.for_stmt.init;
                fprintf(output_file, "int %s = ", init->data.assign.name);
                generate_expr(init->data.assign.expr);
            }
        }


        default:
    }
}