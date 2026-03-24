%{
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct node
{
    char data[20];
    struct node *left;
    struct node *right;
} node;

node* mknode(char *op, node *left, node *right);
node* mkleaf(char *name);
void inorder(node *tree);
void printTree(node *root, int space);

node *root;

int yylex();
void yyerror(char *s);
%}

%union{
    struct node *node;
}

%token <node> ID NUM
%type <node> expr term factor

%left '+' '-'
%left '*' '/'

%%

expr : expr '+' term   { $$ = mknode("+",$1,$3); root=$$; }
     | expr '-' term   { $$ = mknode("-",$1,$3); root=$$; }
     | term            { $$ = $1; root=$$; }
     ;

term : term '*' factor { $$ = mknode("*",$1,$3); }
     | term '/' factor { $$ = mknode("/",$1,$3); }
     | factor          { $$ = $1; }
     ;

factor : '(' expr ')'  { $$ = $2; }
       | ID            { $$ = $1; }
       | NUM           { $$ = $1; }
       ;

%%

/* -------- Node Creation -------- */

node* mknode(char *op,node *left,node *right)
{
    node *newnode = (node*)malloc(sizeof(node));
    strcpy(newnode->data, op);
    newnode->left = left;
    newnode->right = right;
    return newnode;
}

node* mkleaf(char *name)
{
    node *newnode = (node*)malloc(sizeof(node));
    strcpy(newnode->data, name);
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

/* -------- Inorder Traversal -------- */

void inorder(node *tree)
{
    if(tree != NULL)
    {
        inorder(tree->left);
        printf("%s ", tree->data);
        inorder(tree->right);
    }
}

/* -------- Tree Printing (BEST FORMAT) -------- */

void printTree(node *root, int space)
{
    if(root == NULL)
        return;

    space += 6;

    // Right subtree
    printTree(root->right, space);

    // Current node
    printf("\n");
    for(int i = 6; i < space; i++)
        printf(" ");
    printf("(%s)\n", root->data);

    // Left subtree
    printTree(root->left, space);
}

/* -------- Error -------- */

void yyerror(char *s)
{
    printf("Error: %s\n", s);
}

/* -------- Main -------- */

int main()
{
    printf("Enter Expression:\n");
    yyparse();

    printf("\nAbstract Syntax Tree (Inorder Traversal):\n");
    inorder(root);
    printf("\n");

    printf("\nAbstract Syntax Tree:\n");
    printTree(root, 0);

    return 0;
}