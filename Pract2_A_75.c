#include <stdio.h>
#define MAX 20

int main() {
    int stk1[MAX], stk2[MAX];
    int val, ch, i;
    int top1 = -1, top2 = -1;

    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n>> ");
        scanf("%d", &ch);

        switch (ch) {
        case 1: 
            if (top1 == MAX - 1) {
                printf("\nQueue is full\n");
            } else {
                top1++;
                printf("\nEnter value: ");
                scanf("%d", &val);
                stk1[top1] = val;
                printf("%d inserted successfully.\n", val);
            }
            break;

            
        case 2:
            if (top1 == -1) {
                printf("\nQueue is empty\n");
            } else {
                while (top1 >= 0) {
                    top2++;
                    stk2[top2] = stk1[top1];
                    top1--;
                }

                
                printf("\n%d is deleted\n", stk2[top2]);
                top2--;

                while (top2 >= 0) {
                    top1++;
                    stk1[top1] = stk2[top2];
                    top2--;
                }
            }
            break;

        case 3: 
            if (top1 == -1) {
                printf("\nQueue is empty\n");
            } else {
                printf("\nElements in the queue are:\n");
                for (i = 0; i <= top1; i++) {
                    printf("%d ", stk1[i]);
                }
                printf("\n");
            }
            break;

        case 4: 
            printf("\nExited the program.\n");
            return 0;

        default:
            printf("\nInvalid choice! Try Again.\n");
            break;
        }
    }
}
