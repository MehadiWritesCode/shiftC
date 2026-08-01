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
"for"         {return FOR;} 

"=="         { return EQUAL; }
"!="         { return NOT_EQUAL; }
">="         { return GREATER_EQUAL; }
"<="         { return LESS_EQUAL; }
">"          { return GREATER; }
"<"          { return LESS; }

"++"         { return INCREMENT; }      
"--"         { return DECREMENT; }      
"&&"         { return AND; }            
"||"         { return OR; }             
"!"          { return NOT; } 

"+"           {return PLUS;}
"-"           {return MINUS;}
"*"           {return MUL;}
"/"           {return DIV;}
"%"           {return MOD;}

"="           {return ASSIGN;}


"("          {return LEFT_PAREN;}
")"          {return RIGHT_PAREN;}
"{"          {return LEFT_BRACE;}
"}"          {return RIGHT_BRACE;}
";"           {return SEMI;} 

\"([^\"]*)\"  { yylval.name = strdup(yytext + 1); 
                yylval.name[strlen(yylval.name)-1] = '\0'; return STRING; }

[0-9]+          { yylval.number = atoi(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]*  { yylval.name = strdup(yytext); return IDENTIFIER; }

.               { printf("Unknown character: %s\n", yytext); }

%%

int yywrap() {
    return 1;
}