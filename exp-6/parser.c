#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20

char stack[50];
int top = -1;

char input[50];
int ip = 0;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

void printStack() {
    for(int i = 0; i <= top; i++)
        printf("%c", stack[i]);
}

int main() {

    printf("Enter input string (use i for id): ");
    scanf("%s", input);
    strcat(input, "$");

    push('$');
    push('E');

    printf("\nStack\tInput\tAction\n");

    while(top >= 0) {

        printf("\n");
        printStack();
        printf("\t%s\t", input + ip);

        char topSymbol = stack[top];
        char currentInput = input[ip];

        if(topSymbol == currentInput) {
            pop();
            ip++;
            printf("Match %c", currentInput);
        }
        else {

            switch(topSymbol) {

                case 'E':
                    if(currentInput == 'i' || currentInput == '(') {
                        pop();
                        push('X');
                        push('T');
                        printf("E->TE'");
                    }
                    else {
                        printf("Error");
                        return 0;
                    }
                    break;

                case 'X':
                    if(currentInput == '+') {
                        pop();
                        push('X');
                        push('T');
                        push('+');
                        printf("E'->+TE'");
                    }
                    else if(currentInput == ')' || currentInput == '$') {
                        pop();
                        printf("E'->epsilon");
                    }
                    else {
                        printf("Error");
                        return 0;
                    }
                    break;

                case 'T':
                    if(currentInput == 'i' || currentInput == '(') {
                        pop();
                        push('Y');
                        push('F');
                        printf("T->FT'");
                    }
                    else {
                        printf("Error");
                        return 0;
                    }
                    break;

                case 'Y':
                    if(currentInput == '*') {
                        pop();
                        push('Y');
                        push('F');
                        push('*');
                        printf("T'->*FT'");
                    }
                    else if(currentInput == '+' || currentInput == ')' || currentInput == '$') {
                        pop();
                        printf("T'->epsilon");
                    }
                    else {
                        printf("Error");
                        return 0;
                    }
                    break;

                case 'F':
                    if(currentInput == 'i') {
                        pop();
                        push('i');
                        printf("F->id");
                    }
                    else if(currentInput == '(') {
                        pop();
                        push(')');
                        push('E');
                        push('(');
                        printf("F->(E)");
                    }
                    else {
                        printf("Error");
                        return 0;
                    }
                    break;

                default:
                    printf("Error");
                    return 0;
            }
        }
    }

    if(top == -1)
        printf("\n\nString Accepted\n");
    else
        printf("\n\nString Rejected\n");

    return 0;
}