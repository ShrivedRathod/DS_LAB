#include <stdio.h>
#include <string.h>
#define SIZE 10   


typedef struct {
    int roll_no;
    char name[50];
} Student;

Student hashTable[SIZE];


void initTable() {
    for (int i = 0; i < SIZE; i++)
        hashTable[i].roll_no = -1;  // -1 means empty slot
}

// Hash function (simple and easy)
int hashFunction(int key) {
    return key % SIZE;
}

void insert(int roll_no, const char *name) {
    int index = hashFunction(roll_no);

    // If slot is full, move to next slot (linear probing)
    while (hashTable[index].roll_no != -1) {
        index = (index + 1) % SIZE;
    }

    hashTable[index].roll_no = roll_no;
    strcpy(hashTable[index].name, name);

    printf("Inserted: Roll %d, Name %s\n", roll_no, name);
}


void search(int roll_no) {
    int index = hashFunction(roll_no);
    int start = index;  // To detect if we looped back to start

    while (hashTable[index].roll_no != -1) {
        if (hashTable[index].roll_no == roll_no) {
            printf("Found! Roll: %d, Name: %s\n", roll_no, hashTable[index].name);
            return;
        }
        index = (index + 1) % SIZE;

        if (index == start)
            break;  
    }

    printf("Record not found!\n");
}


void display() {
    printf("\n--- Hash Table ---\n");
    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i].roll_no != -1)
            printf("[%d] => Roll: %d, Name: %s\n", i, hashTable[i].roll_no, hashTable[i].name);
        else
            printf("[%d] => Empty\n", i);
    }
}

int main() {
    initTable();

    insert(21, "Aarav");
    insert(32, "Purva");
    insert(43, "Neha");
    insert(54, "Rohan");

    display();

    printf("\nSearching records:\n");
    search(32);  // Found
    search(99);  // Not found

    return 0;
}
