%{
    #include<stdio.h>
    #include <string.h> 
    #include "parser.tab.h"
    
    #define RED     "\x1b[31m"      
    #define YELLOW  "\x1b[33m"      
    #define RESET   "\x1b[0m"       
    #define BOLD    "\x1b[1m"       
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
"input"       {return INPUT;}
"break"       {return BREAK;}      
"continue"    {return CONTINUE;}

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


.  { 
    fprintf(stderr, "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, RED BOLD "❌ LEXICAL ERROR" RESET "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n");
    fprintf(stderr, "Unknown character: '%s'\n", yytext);
    fprintf(stderr, "Character code: %d\n\n", yytext[0]);
    
    fprintf(stderr, YELLOW BOLD "💡 Valid Characters:" RESET "\n");
    fprintf(stderr, "  Letters:     a-z, A-Z, _\n");
    fprintf(stderr, "  Numbers:     0-9\n");
    fprintf(stderr, "  Operators:   +, -, *, /, %%, ==, !=, &&, ||\n");
    fprintf(stderr, "  Symbols:     ( ) { } ; =\n");
    fprintf(stderr, "\n");
    fprintf(stderr, RED BOLD "═══════════════════════════════════════" RESET "\n\n");
}

%%

int yywrap() {
    return 1;
}