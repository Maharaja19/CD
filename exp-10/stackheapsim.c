#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FUN 50
#define MAX_LINE 200

int mode = 0;   // 1 = Stack Mode, 2 = Heap Mode

// ================= STACK =================
struct StackFrame {
    char name[50];
    int address;
    struct StackFrame* next;
};

struct StackFrame* SP = NULL;
int stackAddress = 1000;

// ================= HEAP =================
struct HeapBlock {
    int blockID;
    int address;
    struct HeapBlock* next;
};

struct HeapBlock* heapTop = NULL;
int heapCounter = 1;
int heapAddress = 2000;

// -------- DISPLAY STACK --------
void displayStack() {

    printf("\n===== STACK MEMORY =====\n");
    printf("Higher Memory\n");
    printf("------------------------\n");

    struct StackFrame* temp = SP;
    while (temp != NULL) {
        if (temp == SP)
            printf("| %-10s | Addr: %-5d | <- SP\n",
                   temp->name, temp->address);
        else
            printf("| %-10s | Addr: %-5d |\n",
                   temp->name, temp->address);
        temp = temp->next;
    }

    printf("------------------------\n");
    printf("Lower Memory\n\n");
}

// -------- DISPLAY HEAP --------
void displayHeap() {

    printf("\n===== HEAP MEMORY =====\n");
    printf("Higher Memory\n");
    printf("------------------------\n");

    struct HeapBlock* temp = heapTop;
    while (temp != NULL) {
        if (temp == heapTop)
            printf("| Block %-3d | Addr: %-5d | <- Heap Top\n",
                   temp->blockID, temp->address);
        else
            printf("| Block %-3d | Addr: %-5d |\n",
                   temp->blockID, temp->address);
        temp = temp->next;
    }

    printf("------------------------\n");
    printf("Lower Memory\n\n");
}

void resetMemory() {

    // Reset Stack
    while (SP != NULL) {
        struct StackFrame* temp = SP;
        SP = SP->next;
        free(temp);
    }

    // Reset Heap
    while (heapTop != NULL) {
        struct HeapBlock* temp = heapTop;
        heapTop = heapTop->next;
        free(temp);
    }

    stackAddress = 1000;
    heapAddress = 2000;
    heapCounter = 1;
}

// -------- STACK PUSH --------
void push(char name[]) {

    struct StackFrame* newFrame =
        (struct StackFrame*)malloc(sizeof(struct StackFrame));

    strcpy(newFrame->name, name);

    newFrame->address = stackAddress;
    stackAddress -= 100;   // simulate downward growth

    newFrame->next = SP;   // 🔥 IMPORTANT LINE
    SP = newFrame;

    printf("PUSH -> %s | Addr: %d |\n", name, newFrame->address);

    if (mode == 1)
        displayStack();
}

// -------- STACK POP --------
void pop() {

    if (SP == NULL) return;

    struct StackFrame* temp = SP;

    printf("POP  -> %s | Addr: %d |\n", temp->name, temp->address);
    stackAddress += 100;
    SP = SP->next;
    free(temp);

    if (mode == 1)
        displayStack();
}

// -------- HEAP ALLOCATE --------
void heapAllocate() {

    struct HeapBlock* newBlock =
        (struct HeapBlock*)malloc(sizeof(struct HeapBlock));

    newBlock->blockID = heapCounter++;
    newBlock->address = heapAddress;
    heapAddress += 100;   // simulate upward growth

    newBlock->next = heapTop;
    heapTop = newBlock;

    printf("HEAP ALLOCATED -> Block %d | Addr: %d |\n", newBlock->blockID, newBlock->address);

    if (mode == 2)
        displayHeap();
}

// -------- HEAP FREE --------
void heapFree() {

    if (heapTop == NULL) return;

    struct HeapBlock* temp = heapTop;

    printf("HEAP FREED -> Block %d | Addr: %d |\n",temp->blockID, temp->address);

    heapTop = heapTop->next;
    free(temp);

    if (mode == 2)
        displayHeap();
}

// -------- FUNCTION TABLE --------
char functions[MAX_FUN][50];
int functionCount = 0;

int functionExists(char name[]) {
    for (int i = 0; i < functionCount; i++)
        if (strcmp(functions[i], name) == 0)
            return 1;
    return 0;
}

void collectFunctions(int mode) {

    FILE *fp = fopen("program.txt", "r");

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    char line[MAX_LINE], word[50];
    functionCount = 0;   // Reset

    while (fgets(line, sizeof(line), fp)) {

        if (strstr(line, "(") && strstr(line, "{")) {

            int i = 0, j = 0;

            while (line[i] != '(') {
                if (!isspace(line[i]))
                    word[j++] = line[i];
                else
                    j = 0;
                i++;
            }
            word[j] = '\0';

            if (!functionExists(word))
                strcpy(functions[functionCount++], word);
        }
    }

    fclose(fp);
}

// -------- EXECUTION --------
void execute(char funcName[], int mode) {

    push(funcName);

    FILE *fp = fopen("program.txt", "r");

    char line[MAX_LINE];
    int inside = 0;

    while (fgets(line, sizeof(line), fp)) {

        if (strstr(line, funcName) && strstr(line, "{")) {
            inside = 1;
            continue;
        }

        if (inside) {
            if (mode == 2 && (strstr(line, "malloc") || strstr(line, "calloc")))
                heapAllocate();

            if (mode == 2 && strstr(line, "free"))
                heapFree();

            for (int i = 0; i < functionCount; i++) {

                char callPattern[60];
                sprintf(callPattern, "%s(", functions[i]);

                if (strstr(line, callPattern) &&
                    strcmp(functions[i], funcName) != 0) {

                    execute(functions[i], mode);
                }
            }

            if (strchr(line, '}'))
                break;
        }
    }

    fclose(fp);
    pop();
}

// -------- MAIN --------
int main() {

    int choice;
    while (1) {
        printf("1. Show Stack Management at Runtime\n");
        printf("2. Show Heap Management at Runtime\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 0) exit(0);

        mode = choice;
        resetMemory(); 
        collectFunctions(mode);

        printf("\n===== EXECUTION START =====\n\n");

        execute("main", choice);

        printf("===== EXECUTION END =====\n");
    }
}