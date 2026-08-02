#ifndef AST_H
#define AST_H

typedef enum {
    NODE_NUMBER,
    NODE_STRING,
    NODE_IDENTIFIER,
    NODE_BINOP,
    NODE_ASSIGN,
    NODE_PRINT_EXPR,
    NODE_INPUT,
    NODE_BREAK,           
    NODE_CONTINUE,
    NODE_IF,
    NODE_WHILE,
    NODE_FOR,
    NODE_STATEMENT_LIST,
    OP_MOD,           
    OP_AND,           
    OP_OR,            
    OP_NOT 

}NodeType;

typedef enum{
    OP_PLUS,
    OP_MINUS,
    OP_MUL,
    OP_DIV,
    OP_EQUAL,
    OP_NOT_EQUAL,
    OP_GREATER,
    OP_LESS,
    OP_GREATER_EQUAL,
    OP_LESS_EQUAL
    
}BinOpType;


typedef struct ASTNode ASTNode;

struct ASTNode{
    NodeType type;

    union{
        /* NODE_NUMBER */
        struct{
            int value;
        }number;

        struct{                         
            char *value;
        } string;

        /* NODE_IDENTIFIER */
        struct{
            char *name;
        }identifier;

        /* NODE_BINOP: left OP right */
        struct {
            BinOpType op;
            ASTNode *left;
            ASTNode *right;
        }binop;

         /* NODE_ASSIGN: set name = expr */
         struct{
            char *name;
            ASTNode *expr;
         }assign;

         struct{
            char *name;
         }input;

         struct{                         /* ← নতুন */
            ASTNode *expr;
        } print_expr;

         /* NODE_IF: if (cond) { then_body } else { else_body } */
         struct{
            ASTNode *cond;
            ASTNode *then_body;
            ASTNode *else_body;
         }if_stmt;

         /* NODE_WHILE: while (cond) { body } */
         struct{
            ASTNode *cond;
            ASTNode *body;  
         }while_stmt;

         /* NODE_FOR: for (init; cond; update) { body } */
         struct{
            ASTNode *init;      
            ASTNode *cond;      
            ASTNode *update;    
            ASTNode *body;      
         }for_stmt;

         /* NODE_STATEMENT_LIST: linked list of statements */
         struct{
            ASTNode *statement;
            ASTNode *next;
         }statement_list;

    }data;
    
};

// CONSTRUCTOR FUNCTION FOR EACH NODE TYPE
ASTNode *create_number_node(int value);
ASTNode *create_string_node(char *value);
ASTNode *create_identifier_node(char *name);
ASTNode *create_binop_node(BinOpType op, ASTNode *left, ASTNode *right);
ASTNode *create_assign_node(char *name, ASTNode *expr);
ASTNode *create_print_expr_node(ASTNode *expr); 
ASTNode *create_input_node(char *name);
ASTNode *create_if_node(ASTNode *cond, ASTNode *then_body, ASTNode *else_body);
ASTNode *create_break_node();      
ASTNode *create_continue_node();
ASTNode *create_while_node(ASTNode *cond, ASTNode *body);
ASTNode *create_for_node(ASTNode *init, ASTNode *cond, ASTNode *update, ASTNode *body); 
ASTNode *create_statement_list(ASTNode *statement, ASTNode *next);

// PRINT AST TREE
void print_ast(ASTNode *node, int indent);
#endif