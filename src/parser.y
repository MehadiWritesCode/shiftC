// src/parser.y
%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

void yyerror(const char *s); /* print error when grammar fails */
int yylex();                 /* get next token from Lexer */

ASTNode *root = NULL;
%}

%union {
   int number; 
   char *name;
   struct ASTNode *node;
}

 /* Token Declarations */
%token SET PRINT IF ELSE WHILE FOR SEMI INPUT BREAK CONTINUE
%token PLUS MINUS MUL DIV MOD
%token ASSIGN
%token EQUAL NOT_EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%token INCREMENT DECREMENT AND OR NOT
%token LEFT_PAREN RIGHT_PAREN LEFT_BRACE RIGHT_BRACE
%token <number> NUMBER
%token <name> IDENTIFIER
%token <name> STRING

%type <node> program statement statement_list expr

/* priority order */
%left OR
%left AND
%right NOT
%left EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%left PLUS MINUS
%left MUL DIV MOD
%right INCREMENT DECREMENT


/* grammar rules */
%%

program:
statement_list { root = $1;}
;

statement_list:
  statement_list statement  {$$ = create_statement_list ($2,NULL);
                              ASTNode *temp = $1;
                              while(temp -> data.statement_list.next != NULL){
                                temp = temp -> data.statement_list.next;
                              }
                              temp->data.statement_list.next = $$;
                              $$ = $1;}
  | statement  { $$ = create_statement_list($1, NULL); } /* single statement: just one statement in the program */
; 

statement:
    BREAK                      { $$ = create_break_node(); }      
  | CONTINUE                   { $$ = create_continue_node(); }
  | INPUT IDENTIFIER           { $$ = create_input_node($2); }
  | SET IDENTIFIER ASSIGN expr {$$ = create_assign_node($2, $4);}
  | IDENTIFIER INCREMENT       { $$ = create_assign_node($1, create_binop_node(OP_PLUS, create_identifier_node($1), create_number_node(1))); }
  | IDENTIFIER DECREMENT       { $$ = create_assign_node($1, create_binop_node(OP_MINUS, create_identifier_node($1), create_number_node(1))); } 
  | PRINT expr                 { $$ = create_print_expr_node($2); }
  | IF LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE { $$ = create_if_node($3, $6, NULL); }
  | IF LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE ELSE LEFT_BRACE statement_list RIGHT_BRACE  { $$ = create_if_node($3, $6, $10); }
  | WHILE LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE { $$ = create_while_node($3, $6); }
  | FOR LEFT_PAREN SET IDENTIFIER ASSIGN expr SEMI expr SEMI statement RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE
    { 
      $$ = create_for_node(
        create_assign_node($4, $6),    // init: set i = 0
        $8,                            // condition: i < 5
        $10,                           // statement (i++)
        $13                            // body
      );
    }
;
;

expr:
 expr PLUS expr                { $$ = create_binop_node(OP_PLUS, $1, $3); }
 |expr MINUS expr              { $$ = create_binop_node(OP_MINUS, $1, $3); }
 |expr MUL expr                { $$ = create_binop_node(OP_MUL, $1, $3); }
 |expr DIV expr                { $$ = create_binop_node(OP_DIV, $1, $3); }
 |expr MOD expr                { $$ = create_binop_node(OP_MOD, $1, $3); }          
 |expr AND expr                { $$ = create_binop_node(OP_AND, $1, $3); }          
 |expr OR expr                 { $$ = create_binop_node(OP_OR, $1, $3); }          
 |NOT expr                     { $$ = create_binop_node(OP_NOT, $2, NULL); } 
 |LEFT_PAREN expr RIGHT_PAREN  { $$ = $2; } /* because it is not a operator it is a symbol () */
 |NUMBER                       { $$ = create_number_node($1); }
 |STRING                       { $$ = create_string_node($1); } 
 |IDENTIFIER                   { $$ = create_identifier_node($1); }
 |expr EQUAL expr              { $$ = create_binop_node(OP_EQUAL, $1, $3); }
 |expr NOT_EQUAL expr          { $$ = create_binop_node(OP_NOT_EQUAL, $1, $3); }
 |expr GREATER expr            { $$ = create_binop_node(OP_GREATER, $1, $3); }
 |expr LESS expr               { $$ = create_binop_node(OP_LESS, $1, $3); }
 |expr GREATER_EQUAL expr      { $$ = create_binop_node(OP_GREATER_EQUAL, $1, $3); }
 |expr LESS_EQUAL expr         { $$ = create_binop_node(OP_LESS_EQUAL, $1, $3); }
;

%%

/* error print */
#define RED     "\x1b[31m"
#define YELLOW  "\x1b[33m"
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"

/* Better error message */
void yyerror(const char *s) {
    fprintf(stderr, "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, RED BOLD "❌ SYNTAX ERROR" RESET "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, "Problem: %s\n\n", s);
    
    fprintf(stderr, YELLOW BOLD "📚 Common Patterns:" RESET "\n");
    fprintf(stderr, "  Variable:    set x = 10\n");
    fprintf(stderr, "  Print:       print (x)\n");
    fprintf(stderr, "  Condition:   if (x > 5) { ... }\n");
    fprintf(stderr, "  Loop:        while (x < 10) { ... }\n");
    fprintf(stderr, "  For Loop:    for (set i = 0; i < 5; i++) { ... }\n");
    fprintf(stderr, "\n");
    
    fprintf(stderr, YELLOW BOLD "💡 Quick Tips:" RESET "\n");
    fprintf(stderr, "  • Use 'set' for variables\n");
    fprintf(stderr, "  • Use 'print' for output\n");
    fprintf(stderr, "  • Braces required: { }\n");
    fprintf(stderr, "  • Semicolons in for loop only\n");
    fprintf(stderr, "\n");
    
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n\n");
}