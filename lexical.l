%{
#include "parser.tab.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
void print_token(const char* type, const char* text) {
    printf("%-30s %s\n", type, text);
}
%}

%option noyywrap
%option noinput
%option nounput
%option yylineno

%x COMMENT

ID      [A-Za-z_][A-Za-z0-9_]*
WS      [ \t\r]+
NEWLINE \n
DIGITS  [0-9]+

%%

{WS}            ;
{NEWLINE}       ;
"//"[^\n]*      ;
"/*"            { BEGIN(COMMENT); }
<COMMENT>"*/"   { BEGIN(INITIAL); }
<COMMENT>\n     ;
<COMMENT>.      ;

"int"           { print_token("Keyword:", yytext); return INT; }
"if"            { print_token("Keyword:", yytext); return IF; }
"else"          { print_token("Keyword:", yytext); return ELSE; }
"while"         { print_token("Keyword:", yytext); return WHILE; }
"return"        { print_token("Keyword:", yytext); return RETURN; }
"def"           { print_token("Keyword:", yytext); return DEF; }

{ID}            { print_token("Identifier:", yytext); yylval.str  = strdup(yytext); return ID; }
{DIGITS}        { print_token("Constant:", yytext);   yylval.ival = atoi(yytext);   return NUM; }

"=="            { print_token("Relational/Assignment Operator:", yytext); return EQ; }
"!="            { print_token("Relational/Assignment Operator:", yytext); return NE; }
"<="            { print_token("Relational/Assignment Operator:", yytext); return LE; }
">="            { print_token("Relational/Assignment Operator:", yytext); return GE; }
"<"             { print_token("Relational/Assignment Operator:", yytext); return LT; }
">"             { print_token("Relational/Assignment Operator:", yytext); return GT; }
"="             { print_token("Relational/Assignment Operator:", yytext); return ASSIGN; }

"+"             { print_token("Arithmetic Operator:", yytext); return PLUS; }
"-"             { print_token("Arithmetic Operator:", yytext); return MINUS; }
"*"             { print_token("Arithmetic Operator:", yytext); return MUL; }
"/"             { print_token("Arithmetic Operator:", yytext); return DIV; }

";"             { print_token("Punctuation:", yytext); return SEMICOLON; }
","             { print_token("Punctuation:", yytext); return COMMA; }
"("             { print_token("Parenthesis:", yytext); return LPAREN; }
")"             { print_token("Parenthesis:", yytext); return RPAREN; }
"{"             { print_token("Parenthesis:", yytext); return LBRACE; }
"}"             { print_token("Parenthesis:", yytext); return RBRACE; }

.               ;

%%
