%{
    #include<stdio.h>
    #include <string.h> 
    #include "parser.tab.h"
%}

%%

[ \t\r\n]+    { /* skip whitespace */} 
"//"[^\n]*     { /* skip single-line comment */ }
"/*"[^*]*"*/"  { /* skip multi-line comment */ }


"set"         {return SET;}
"print"       {return PRINT;}
"if"          {return IF;}
"else"        {return ELSE;}
"while"       {return WHILE;}


"=="         { return EQUAL; }
">="         { return GREATER_EQUAL; }
"<="         { return LESS_EQUAL; }
">"          { return GREATER; }
"<"          { return LESS; }


"+"           {return PLUS;}
"-"           {return MINUS;}
"*"           {return MUL;}
"/"           {return DIV;}


"="           {return ASSIGN;}


"("          {return LEFT_PAREN;}
")"          {return RIGHT_PAREN;}
"{"          {return LEFT_BRACE;}
"}"          {return RIGHT_BRACE;}

\"[^\"]*\"    { yylval.name = strdup(yytext); return STRING; } 

[0-9]+          { yylval.number = atoi(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]*  { yylval.name = strdup(yytext); return IDENTIFIER; }

.               { printf("Unknown character: %s\n", yytext); }

%%

int yywrap() {
    return 1;
}