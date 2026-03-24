%{
#include <stdio.h>
#include <stdlib.h>

int yylex(void);
int yyerror(char *s);
%}

%token ID

%%
variable : ID ;
%%

int main() {
    printf("Enter variable name:\n");
    yyparse();
    printf("Valid variable name\n");
    return 0;
}

int yyerror(char *s) {
    printf("Invalid variable name\n");
    exit(1);
}
