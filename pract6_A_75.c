#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Employee {
    char name[50];
    float salary;
    struct Employee *left, *right;
};

struct Employee* createNode(char name[], float salary) {
    struct Employee* newNode = (struct Employee*)malloc(sizeof(struct Employee));
    strcpy(newNode->name, name);
    newNode->salary = salary;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Employee* insert(struct Employee* root, char name[], float salary) {
    if (root == NULL)
        return createNode(name, salary);

    if (salary < root->salary)
        root->left = insert(root->left, name, salary);
    else
        root->right = insert(root->right, name, salary);

    return root;
}

void displayInOrder(struct Employee* root) {
    if (root == NULL)
        return;

    displayInOrder(root->left);
    printf("Name: %-20s | Salary: %.2f\n", root->name, root->salary);
    displayInOrder(root->right);
}

struct Employee* findMin(struct Employee* root) {
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;
    return root;
}
struct Employee* findMax(struct Employee* root) {
    if (root == NULL)
        return NULL;

    while (root->right != NULL)
        root = root->right;
    return root;
}

float totalSalary(struct Employee* root) {
    if (root == NULL)
        return 0.0;
    return root->salary + totalSalary(root->left) + totalSalary(root->right);
}

int main() {
    struct Employee* root = NULL;
    int choice;
    char name[50];
    float salary;

    do {
        printf("\n=== Employee Database Menu ===\n");
        printf("1. Add Employee\n");
        printf("2. Display Employees (sorted by salary)\n");
        printf("3. Display Employee with Maximum Salary\n");
        printf("4. Display Employee with Minimum Salary\n");
        printf("5. Display Total Monthly Salary Expense\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Employee Name: ");
                scanf("%s", name);
                printf("Enter Employee Salary: ");
                scanf("%f", &salary);
                root = insert(root, name, salary);
                break;

            case 2:
                if (root == NULL)
                    printf("No employees in the database.\n");
                else {
                    printf("\nEmployees sorted by Salary:\n");
                    displayInOrder(root);
                }
                break;

            case 3: {
                struct Employee* maxEmp = findMax(root);
                if (maxEmp)
                    printf("\nEmployee with Maximum Salary:\nName: %s | Salary: %.2f\n",
                           maxEmp->name, maxEmp->salary);
                else
                    printf("No employees in the database.\n");
                break;
            }

            case 4: {
                struct Employee* minEmp = findMin(root);
                if (minEmp)
                    printf("\nEmployee with Minimum Salary:\nName: %s | Salary: %.2f\n",
                           minEmp->name, minEmp->salary);
                else
                    printf("No employees in the database.\n");
                break;
            }

            case 5:
                printf("\nTotal Monthly Salary Expense: %.2f\n", totalSalary(root));
                break;

            case 6:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    } while(choice != 6);

    return 0;
}