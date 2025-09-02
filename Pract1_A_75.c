#include <stdio.h>
#include <stdlib.h>
#define SIZE 20

int main() {
    char mainStack[SIZE], undoStack[SIZE];
    int topMain = -1, topUndo = -1;
    int choice;
    char element;

    while (1) {
        printf("\nMenu:\n1. Push\n2. Pop\n3. Undo\n4. Redo\n5. Exit\n>> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (topMain == SIZE - 1) {
                    printf("Stack overflow!\n");
                } else {
                    printf("Enter character to push: ");
                    scanf(" %c", &element);
                    mainStack[++topMain] = element;
                    printf("%c pushed.\n", element);
                }

                if (topMain == -1) {
                    printf("Stack is empty.\n");
                } else {
                    printf("Stack now: ");
                    for (int i = 0; i <= topMain; i++)
                        printf("%c ", mainStack[i]);
                    printf("\n");
                }
                break;

            case 2:
                if (topMain == -1) {
                    printf("Stack underflow!\n");
                } else {
                    printf("%c popped.\n", mainStack[topMain]);
                    undoStack[++topUndo] = mainStack[topMain--];
                }

                if (topMain == -1) {
                    printf("Stack is empty.\n");
                } else {
                    printf("Stack now: ");
                    for (int i = 0; i <= topMain; i++)
                        printf("%c ", mainStack[i]);
                    printf("\n");
                }
                break;

            case 3:
                if (topMain == -1) {
                    printf("No actions to undo.\n");
                } else {
                    printf("Undoing %c\n", mainStack[topMain]);
                    undoStack[++topUndo] = mainStack[topMain--];
                }

                if (topMain == -1)
                    printf("Stack is empty.\n");
                else {
                    printf("Stack now: ");
                    for (int i = 0; i <= topMain; i++)
                        printf("%c ", mainStack[i]);
                    printf("\n");
                }
                break;

            case 4:
                if (topUndo == -1) {
                    printf("No actions to redo.\n");
                } else {
                    printf("Redoing %c\n", undoStack[topUndo]);
                    mainStack[++topMain] = undoStack[topUndo--];
                }

                if (topMain == -1)
                    printf("Stack is empty.\n");
                else {
                    printf("Stack now: ");
                    for (int i = 0; i <= topMain; i++)
                        printf("%c ", mainStack[i]);
                    printf("\n");
                }
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid input!\n");
        }
    }

    return 0;
}