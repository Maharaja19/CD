%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int temp = 1;

char* newtemp()
{
    char *t = (char*)malloc(10);
    sprintf(t,"t%d",temp++);
    return t;
}

void yyerror(char *s);
int yylex();
%}

%union
{
    char *str;
}

%token <str> ID NUM
%type <str> expr

%left '+' '-'
%left '*' '/'

%%

expr : expr '+' expr
     {
        char *t = newtemp();
        printf("%s = %s + %s\n",t,$1,$3);
        $$ = t;
     }
     | expr '-' expr
     {
        char *t = newtemp();
        printf("%s = %s - %s\n",t,$1,$3);
        $$ = t;
     }
     | expr '*' expr
     {
        char *t = newtemp();
        printf("%s = %s * %s\n",t,$1,$3);
        $$ = t;
     }
     | expr '/' expr
     {
        char *t = newtemp();
        printf("%s = %s / %s\n",t,$1,$3);
        $$ = t;
     }
     | '(' expr ')'
     {
        $$ = $2;
     }
     | ID
     {
        $$ = $1;
     }
     | NUM
     {
        $$ = $1;
     }
     ;

%%

void yyerror(char *s)
{
    printf("Error\n");
}

int main()
{
    printf("Enter Expression:\n");
    yyparse();
    return 0;
}