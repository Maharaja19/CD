%{
#include "ast.tab.h"
#include<string.h>
#include<stdlib.h>

typedef struct node
{
    char data[20];
    struct node *left;
    struct node *right;
}node;

node* mkleaf(char *name);
%}

%%

[0-9]+      { yylval.node = mkleaf(yytext); return NUM; }

[a-zA-Z]+   { yylval.node = mkleaf(yytext); return ID; }

"+"         return '+';
"-"         return '-';
"*"         return '*';
"/"         return '/';
"("         return '(';
")"         return ')';

[ \t\n]     ;

.           return yytext[0];

%%

int yywrap()
{
    return 1;
}