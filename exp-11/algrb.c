#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// 🔹 Check if string is number
int isNumber(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

// 🔹 Check power of 2
int isPowerOfTwo(int n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

int main() {
    char result[10], op1[10], op2[10], op;
    char input[50];

    while (1) {
        printf("\nEnter expression (or 'exit'): ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0)
            break;

        sscanf(input, "%[^=]=%[^+-*/]%c%s", result, op1, &op, op2);

        // 🔥 1. CONSTANT FOLDING (Highest priority)
        if (isNumber(op1) && isNumber(op2)) {
            int a = atoi(op1);
            int b = atoi(op2);
            int res;

            switch (op) {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/': res = a / b; break;
                default:
                    printf("Invalid operator\n");
                    continue;
            }

            printf("After Constant Folding: %s = %d\n", result, res);
        }

        // 🔥 2. ALGEBRAIC SIMPLIFICATION
        else if (op == '+') {
            if (strcmp(op2, "0") == 0)
                printf("After Algebraic Simplification: %s = %s\n", result, op1);
            else if (strcmp(op1, "0") == 0)
                printf("After Algebraic Simplification: %s = %s\n", result, op2);
            else
                printf("No Optimization\n");
        }
        else if (op == '*') {
            if (strcmp(op2, "1") == 0)
                printf("After Algebraic Simplification: %s = %s\n", result, op1);
            else if (strcmp(op1, "1") == 0)
                printf("After Algebraic Simplification: %s = %s\n", result, op2);
            else if (strcmp(op1, "0") == 0 || strcmp(op2, "0") == 0)
                printf("After Algebraic Simplification: %s = 0\n", result);

            // 🔥 3. STRENGTH REDUCTION
            else if (isNumber(op2)) {
                int num = atoi(op2);
                if (isPowerOfTwo(num)) {
                    int shift = log2(num);
                    printf("After Strength Reduction: %s = %s << %d\n", result, op1, shift);
                } else {
                    printf("No Optimization\n");
                }
            }
            else {
                printf("No Optimization\n");
            }
        }
        else {
            printf("No Optimization\n");
        }
    }

    return 0;
}