#include <stdio.h>
#include <string.h>

int main() {
    char op, arg1[10], arg2[10], result[10];

    printf("Enter TAC statements (type 'exit' to stop):\n");

    while (1) {
        printf("\nEnter: ");
        scanf("%s", result);

        if (strcmp(result, "exit") == 0)
            break;

        scanf(" = %s %c %s", arg1, &op, arg2);

        if (op == '+') {
            printf("MOV AX, %s\n", arg1);
            printf("ADD AX, %s\n", arg2);
            printf("MOV %s, AX\n", result);
        }
        else if (op == '-') {
            printf("MOV AX, %s\n", arg1);
            printf("SUB AX, %s\n", arg2);
            printf("MOV %s, AX\n", result);
        }
        else if (op == '*') {
            printf("MOV AX, %s\n", arg1);
            printf("MUL %s\n", arg2);
            printf("MOV %s, AX\n", result);
        }
        else if (op == '/') {
            printf("MOV AX, %s\n", arg1);
            printf("DIV %s\n", arg2);
            printf("MOV %s, AX\n", result);
        }
    }

    return 0;
}