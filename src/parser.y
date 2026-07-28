// src/parser.y
%{
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s); /* print error when grammar fails */
int yylex();                 /* get next token from Lexer */
%}

%union {
   int number; 
   char *name;
}

 /* Token Declarations */
%token SET PRINT IF ELSE WHILE
%token PLUS MINUS MUL DIV
%token ASSIGN
%token EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%token LEFT_PAREN RIGHT_PAREN LEFT_BRACE RIGHT_BRACE
%token <number> NUMBER
%token <name> IDENTIFIER

/* priority order */
%left EQUAL GREATER LESS GREATER_EQUAL LESS_EQUAL
%left PLUS MINUS
%left MUL DIV


/* grammar rules */
%%

program:
statement_list
;

statement_list:
  statement_list statement
  | statement  /* single statement: just one statement in the program */
; 

statement:
    SET IDENTIFIER ASSIGN expr
  | PRINT IDENTIFIER
  | IF LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE
  | IF LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE ELSE LEFT_BRACE statement_list RIGHT_BRACE
  | WHILE LEFT_PAREN expr RIGHT_PAREN LEFT_BRACE statement_list RIGHT_BRACE
;

expr:
 expr PLUS expr
 |expr MINUS expr
 |expr MUL expr
 |expr DIV expr
 |LEFT_PAREN expr RIGHT_PAREN   /* because it is not a operator it is a symbol () */
 |NUMBER
 |IDENTIFIER
 |expr EQUAL expr
 |expr GREATER expr
 |expr LESS expr
 |expr GREATER_EQUAL expr
 |expr LESS_EQUAL expr
;

%%

/* error print */
void yyerror(const char *s) {
    printf("Syntax Error: %s\n", s);
}