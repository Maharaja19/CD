%{
#include "parser.tab.h"
#include <stdlib.h>
%}

%%

[0-9]+      { yylval = atoi(yytext); return NUMBER; }
[ \t]       ;                 /* Ignore spaces */
\n          return 0;

"+"         return PLUS;
"*"         return MUL;
"("         return LPAREN;
")"         return RPAREN;

.           { printf("Invalid character: %s\n", yytext); }

%%

int yywrap()
{
    return 1;
}