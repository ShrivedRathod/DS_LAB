#include <stdio.h>
#include <stdlib.h>

// Node structure for each bill
struct Node {
    int billNo;
    float amount;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(int billNo, float amount) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->billNo = billNo;
    newNode->amount = amount;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a new bill at the end
void insertBill(struct Node** head, int billNo, float amount) {
    struct Node* newNode = createNode(billNo, amount);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

// Function to display all bills
void displayBills(struct Node* head) {
    if (head == NULL) {
        printf("\nNo bills recorded yet.\n");
        return;
    }
    printf("\n--- Coffee Shop Bills ---\n");
    struct Node* temp = head;
    while (temp != NULL) {
        printf("Bill No: %d\tAmount: ₹%.2f\n", temp->billNo, temp->amount);
        temp = temp->next;
    }
}

// Function to calculate total sale
float totalSale(struct Node* head) {
    float total = 0;
    struct Node* temp = head;
    while (temp != NULL) {
        total += temp->amount;
        temp = temp->next;
    }
    return total;
}

// Function to find maximum and minimum bill
void findMaxMin(struct Node* head, float* max, float* min) {
    if (head == NULL) {
        *max = *min = 0;
        return;
    }
    *max = *min = head->amount;
    struct Node* temp = head->next;
    while (temp != NULL) {
        if (temp->amount > *max)
            *max = temp->amount;
        if (temp->amount < *min)
            *min = temp->amount;
        temp = temp->next;
    }
}

// Main function
int main() {
    struct Node* head = NULL;
    int choice, billNo;
    float amount;
    float max, min;

    do {
        printf("\n====== Coffee Shop Menu ======\n");
        printf("1. Add Bill\n");
        printf("2. Display All Bills\n");
        printf("3. Display Total Sale of the Day\n");
        printf("4. Display Maximum and Minimum Bill\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Bill No: ");
                scanf("%d", &billNo);
                printf("Enter Bill Amount (₹): ");
                scanf("%f", &amount);
                insertBill(&head, billNo, amount);
                printf("Bill added successfully!\n");
                break;

            case 2:
                displayBills(head);
                break;

            case 3:
                printf("Total Sale of the Day = ₹%.2f\n", totalSale(head));
                break;

            case 4:
                findMaxMin(head, &max, &min);
                if (head == NULL)
                    printf("No bills to analyze!\n");
                else
                    printf("Maximum Bill = ₹%.2f\nMinimum Bill = ₹%.2f\n", max, min);
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 5);

    return 0;
}
