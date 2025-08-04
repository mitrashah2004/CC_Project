%{
#include <stdio.h>
#include <string.h>
#include "parser.tab.h"

int line_number = 1;
%}

%%
#.*             ; /* Skip comments */
[ \t]           ; /* skip whitespace */
\n              { line_number++; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
[0-9]+(\.[0-9]+)?  { yylval.number = atof(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]*  { yylval.string = strdup(yytext); return ID; }
\"[^\"]*\"      { 
                   /* Remove quotes from string literals */
                   yytext[strlen(yytext)-1] = '\0';
                   yylval.string = strdup(yytext+1);
                   return STRING;
                }
"="             { return ASSIGN; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MULTIPLY; }
"/"             { return DIVIDE; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
"["             { return LBRACKET; }
"]"             { return RBRACKET; }
","             { return COMMA; }
";"             { return SEMICOLON; }
"$"             { return DOLLAR; }
"=="            { return EQ; }
"!="            { return NEQ; }
"<"             { return LT; }
"<="            { return LTE; }
">"             { return GT; }
">="            { return GTE; }
"&&"            { return AND; }
"||"            { return OR; }
"!"             { return NOT; }
.               { printf("Unexpected character: %s\n", yytext); }

%%

int yywrap(void) {
    return 1;
} 