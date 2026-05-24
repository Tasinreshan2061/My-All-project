#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float cgpa;
    struct Student* next;
};

struct Student* head = NULL;

// Create new student node
struct Student* createStudent(int id, char name[], float cgpa) {
    struct Student* newNode = (struct Student*)malloc(sizeof(struct Student));
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->cgpa = cgpa;
    newNode->next = NULL;
    return newNode;
}

// Add student
void addStudent() {
    int id;
    char name[50];
    float cgpa;

    printf("Enter ID: ");
    scanf("%d", &id);
    printf("Enter Name: ");
    scanf(" %[^\n]", name);
    printf("Enter CGPA: ");
    scanf("%f", &cgpa);

    struct Student* newNode = createStudent(id, name, cgpa);

    newNode->next = head;
    head = newNode;

    printf("Student Added Successfully!\n");
}

// Display students
void displayStudents() {
    struct Student* temp = head;

    if (temp == NULL) {
        printf("No records found.\n");
        return;
    }

    while (temp != NULL) {
        printf("ID: %d | Name: %s | CGPA: %.2f\n", temp->id, temp->name, temp->cgpa);
        temp = temp->next;
    }
}

// Search student
void searchStudent() {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);

    struct Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Found: %s | CGPA: %.2f\n", temp->name, temp->cgpa);
            return;
        }
        temp = temp->next;
    }

    printf("Student Not Found.\n");
}

// Delete student
void deleteStudent() {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);

    struct Student *temp = head, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("Student Deleted Successfully!\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student Not Found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("Student Deleted Successfully!\n");
}

// Update student
void updateStudent() {
    int id;
    printf("Enter ID to update: ");
    scanf("%d", &id);

    struct Student* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", temp->name);
            printf("Enter new CGPA: ");
            scanf("%f", &temp->cgpa);
            printf("Student Updated Successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Student Not Found.\n");
}

// Sort by CGPA (Bubble Sort)
void sortStudents() {
    if (head == NULL) return;

    struct Student *i, *j;
    for (i = head; i->next != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {
            if (i->cgpa < j->cgpa) {
                int tempId = i->id;
                char tempName[50];
                float tempCgpa = i->cgpa;

                strcpy(tempName, i->name);

                i->id = j->id;
                strcpy(i->name, j->name);
                i->cgpa = j->cgpa;

                j->id = tempId;
                strcpy(j->name, tempName);
                j->cgpa = tempCgpa;
            }
        }
    }

    printf("Students Sorted by CGPA (Descending).\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Student Record Management ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Sort by CGPA\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: sortStudents(); break;
            case 7: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
