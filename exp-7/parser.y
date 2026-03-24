%{
#include <stdio.h>
#include <stdlib.h>

int yylex();
int yyerror(const char *s);

/* Enable debug */
int yydebug = 1;
%}

/* Enable Bison debug mode */
%debug

%token NUMBER PLUS MUL LPAREN RPAREN

%left PLUS
%left MUL

%%

input:
      expr   { printf("Result = %d\n", $1); }
      ;

expr:
      expr PLUS term    { $$ = $1 + $3; }
    | term              { $$ = $1; }
    ;

term:
      term MUL factor   { $$ = $1 * $3; }
    | factor            { $$ = $1; }
    ;

factor:
      LPAREN expr RPAREN   { $$ = $2; }
    | NUMBER               { $$ = $1; }
    ;

%%

int main()
{
    printf("Enter arithmetic expression:\n");
    yyparse();
    return 0;
}

int yyerror(const char *s)
{
    printf("Error: %s\n", s);
    return 0;
}