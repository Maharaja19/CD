#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STATES 50
#define MAX_COL 10

char *terminals[] = {"NUMBER","PLUS","MUL","LPAREN","RPAREN","$"};
char *nonterminals[] = {"expr","term","factor"};

char action[MAX_STATES][6][20];
char gototable[MAX_STATES][3][20];

int main() {
    FILE *fp;
    char line[256];
    int state = -1;

    fp = fopen("parser.output","r");
    if(fp==NULL){
        printf("Cannot open parser.output\n");
        return 1;
    }

    while(fgets(line,sizeof(line),fp)){

        if(strncmp(line,"State",5)==0){
            sscanf(line,"State %d",&state);
        }

        if(state>=0){

            if(strstr(line,"shift")){
                char symbol[50];
                int st;
                sscanf(line," %s shift, and go to state %d",symbol,&st);

                for(int i=0;i<6;i++)
                    if(strcmp(symbol,terminals[i])==0)
                        sprintf(action[state][i],"S%d",st);
            }

            if(strstr(line,"reduce")){
                char symbol[50];
                int rule;
                sscanf(line," %s reduce using rule %d",symbol,&rule);

                for(int i=0;i<6;i++)
                    if(strcmp(symbol,terminals[i])==0)
                        sprintf(action[state][i],"R%d",rule);
            }

            if(strstr(line,"go to state") && !strstr(line,"shift")){
                char symbol[50];
                int st;
                sscanf(line," %s go to state %d",symbol,&st);

                for(int i=0;i<3;i++)
                    if(strcmp(symbol,nonterminals[i])==0)
                        sprintf(gototable[state][i],"%d",st);
            }

            if(strstr(line,"accept")){
                strcpy(action[state][5],"ACC");
            }
        }
    }

    fclose(fp);

    /* Print table */

    printf("\n================ LR PARSING TABLE ================\n\n");

    printf("State | NUMBER | PLUS | MUL | LPAREN | RPAREN |  $  || expr | term | factor\n");
    printf("-------------------------------------------------------------------------------\n");

    for(int i=0;i<20;i++){
        int empty=1;
        for(int j=0;j<6;j++)
            if(strlen(action[i][j])>0) empty=0;

        if(empty) continue;

        printf("%5d |",i);

        for(int j=0;j<6;j++){
            if(strlen(action[i][j])==0)
                printf("   -   |");
            else
                printf(" %-5s |",action[i][j]);
        }

        printf("|");

        for(int j=0;j<3;j++){
            if(strlen(gototable[i][j])==0)
                printf("   -   |");
            else
                printf(" %-5s |",gototable[i][j]);
        }

        printf("\n");
    }

    return 0;
}