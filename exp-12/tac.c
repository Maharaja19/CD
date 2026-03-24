#include <stdio.h>
#include <string.h>

#define MAX 20

char code[MAX][100];
int leader[MAX], block[MAX];
int n, blockCount = 0;

// 🔹 Find Leaders
void findLeaders() {
    leader[0] = 1;

    for (int i = 0; i < n; i++) {
        if (strstr(code[i], "goto")) {
            int target;
            sscanf(strstr(code[i], "goto"), "goto %d", &target);

            leader[target - 1] = 1;

            if (i + 1 < n)
                leader[i + 1] = 1;
        }
    }
}

// 🔹 Assign block numbers
void assignBlocks() {
    int currentBlock = 0;

    for (int i = 0; i < n; i++) {
        if (leader[i]) {
            currentBlock++;
        }
        block[i] = currentBlock;
    }
    blockCount = currentBlock;
}

// 🔹 Print basic blocks
void formBlocks() {
    printf("\nBasic Blocks:\n");

    for (int b = 1; b <= blockCount; b++) {
        printf("\nB%d:\n", b);
        for (int i = 0; i < n; i++) {
            if (block[i] == b) {
                printf("%s\n", code[i]);
            }
        }
    }
}

// 🔹 Generate DOT file
void generateDot() {
    FILE *fp = fopen("flow.dot", "w");

    fprintf(fp, "digraph G {\n");

    for (int i = 0; i < n; i++) {
        int currentBlock = block[i];

        if (strstr(code[i], "goto")) {
            int target;
            sscanf(strstr(code[i], "goto"), "goto %d", &target);

            int targetBlock = block[target - 1];
            fprintf(fp, "    B%d -> B%d;\n", currentBlock, targetBlock);
        } 
        else if (i < n - 1) {
            int nextBlock = block[i + 1];
            if (currentBlock != nextBlock) {
                fprintf(fp, "    B%d -> B%d;\n", currentBlock, nextBlock);
            }
        }
    }

    fprintf(fp, "}\n");
    fclose(fp);

    printf("\nDOT file 'flow.dot' generated successfully!\n");
}

// 🔹 Main
int main() {
    printf("Enter number of statements: ");
    scanf("%d", &n);
    getchar();

    printf("Enter TAC statements:\n");

    for (int i = 0; i < n; i++) {
        fgets(code[i], sizeof(code[i]), stdin);
        code[i][strcspn(code[i], "\n")] = '\0';
        leader[i] = 0;
    }

    findLeaders();
    assignBlocks();
    formBlocks();
    generateDot();

    return 0;
}