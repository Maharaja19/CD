%{
#include <stdio.h>
%}

KEYWORDS     (int|float|if|else|while|return)
IDENTIFIERS  [a-zA-Z_][a-zA-Z0-9_]*
OPERATORS    [+\-*/=]
SEPARATORS   [;(){}]
NUMBERS      [0-9]+

%%
{KEYWORDS}        { printf("KEYWORD : %s\n", yytext); }
{IDENTIFIERS}     { printf("IDENTIFIER : %s\n", yytext); }
{NUMBERS}         { printf("NUMBER : %s\n", yytext); }
{OPERATORS}       { printf("OPERATOR : %s\n", yytext); }
{SEPARATORS}      { printf("SEPARATOR : %s\n", yytext); }
[ \t\n]           ;   /* ignore whitespace */
.                 { printf("INVALID : %s\n", yytext); }
%%

int yywrap() {
    return 1;
}

int main() {
    yylex();
    return 0;
}
