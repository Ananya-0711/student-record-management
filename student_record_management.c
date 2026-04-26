#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for each student node
struct Student {
    int roll;
    char name[30];
    char branch[10];
    struct Student *next;
};

struct Student *head = NULL; 

// Function to create a new student node
struct Student* createNode(int roll, char name[], char branch[]) {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    newNode->roll = roll;
    strcpy(newNode->name, name);
    strcpy(newNode->branch, branch);
    newNode->next = NULL;
    return newNode;
}

// Insert student at end of list
void addStudent() {
    int roll;
    char name[30], branch[10];

    printf("Enter Roll No: ");
    scanf("%d", &roll);
    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter Branch: ");
    scanf("%s", branch);

    struct Student *newNode = createNode(roll, name, branch);

    if (head == NULL) {
        head = newNode;
    } else {
        struct Student *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("\nStudent added successfully!\n");
}

// Search student by roll number
void searchStudent() {
    int roll;
    printf("Enter Roll No to Search: ");
    scanf("%d", &roll);

    struct Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            printf("\nStudent Found:\n");
            printf("Roll: %d\nName: %s\nBranch: %s\n", temp->roll, temp->name, temp->branch);
            return;
        }
        temp = temp->next;
    }
    printf("\nStudent not found!\n");
}

// Delete student from list
void deleteStudent() {
    int roll;
    printf("Enter Roll No to Delete: ");
    scanf("%d", &roll);

    struct Student *temp = head, *prev = NULL;

    // If head node is to be deleted
    if (temp != NULL && temp->roll == roll) {
        head = temp->next;
        free(temp);
        printf("\nStudent deleted successfully!\n");
        return;
    }

    // Search for the node
    while (temp != NULL && temp->roll != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nStudent not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("\nStudent deleted successfully!\n");
}

// Display all students
void displayStudents() {
    if (head == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    struct Student *temp = head;
    printf("\n--- Student Records ---\n");
    while (temp != NULL) {
        printf("Roll: %d | Name: %s | Branch: %s\n",
               temp->roll, temp->name, temp->branch);
        temp = temp->next;
    }
}

// Main menu
int main() {
    int choice;
    printf("------ Student Record Management System ------\n");

    while (1) {
        printf("\n1. Add Student");
        printf("\n2. Search Student");
        printf("\n3. Delete Student");
        printf("\n4. Display All Students");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: searchStudent(); break;
            case 3: deleteStudent(); break;
            case 4: displayStudents(); break;
            case 5: printf("\nExiting...\n"); exit(0);
            default: printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}
