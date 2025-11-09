// student_management.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student_management.h"
#include "bus_management.h" // Needed for findBus() in deleteStudent

StudentNode *studentListHead = NULL;
const char *STUDENT_FILE = "students.txt";

// Implementations for createStudentNode, addStudent, deleteStudent, 
// searchStudent, displayStudents, saveStudentsToFile, loadStudentsFromFile...

StudentNode *createStudentNode(int roll, const char *name) {
    StudentNode *newNode = (StudentNode *)malloc(sizeof(StudentNode));
    if (newNode == NULL) {
        perror("Memory allocation failed for StudentNode");
        return NULL;
    }
    newNode->student.rollNumber = roll;
    strncpy(newNode->student.name, name, MAX_NAME_LENGTH - 1);
    newNode->student.name[MAX_NAME_LENGTH - 1] = '\0';
    newNode->student.bookedBusID = 0;
    newNode->next = NULL;
    return newNode;
}

void addStudent(StudentNode **head, StudentNode *newNode) {
    if (newNode == NULL) return;
    if (*head == NULL) {
        *head = newNode;
    } else {
        StudentNode *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("Student %s (Roll: %d) registered successfully.\n", newNode->student.name, newNode->student.rollNumber);
}

int deleteStudent(StudentNode **head, int rollNumber) {
    StudentNode *current = *head;
    StudentNode *prev = NULL;

    while (current != NULL && current->student.rollNumber != rollNumber) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Student with Roll %d not found.\n", rollNumber);
        return 0;
    }

    if (current->student.bookedBusID != 0) {
        Bus *bus = findBus(current->student.bookedBusID);
        if (bus) {
            bus->bookedSeats--;
            printf("Associated booking on Bus %d cancelled.\n", bus->busID);
        }
    }

    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }

    printf("Student %s (Roll: %d) record deleted.\n", current->student.name, current->student.rollNumber);
    free(current);
    return 1;
}

Student *searchStudent(StudentNode *head, int rollNumber) {
    StudentNode *current = head;
    while (current != NULL) {
        if (current->student.rollNumber == rollNumber) {
            return &(current->student);
        }
        current = current->next;
    }
    return NULL;
}

void displayStudents(StudentNode *head) {
    StudentNode *current = head;
    if (current == NULL) {
        printf("No student records found.\n");
        return;
    }
    printf("\n--- All Student Records ---\n");
    while (current != NULL) {
        printf("Roll: %-5d | Name: %-20s | Bus ID: %d\n", 
               current->student.rollNumber, 
               current->student.name, 
               current->student.bookedBusID);
        current = current->next;
    }
    printf("---------------------------\n");
}

void saveStudentsToFile(StudentNode *head) {
    FILE *file = fopen(STUDENT_FILE, "w");
    if (file == NULL) {
        perror("Error opening students file for writing");
        return;
    }
    StudentNode *current = head;
    while (current != NULL) {
        fprintf(file, "%d,%s,%d\n", 
                current->student.rollNumber, 
                current->student.name, 
                current->student.bookedBusID);
        current = current->next;
    }
    fclose(file);
    printf("Student data saved to %s.\n", STUDENT_FILE);
}

void loadStudentsFromFile(StudentNode **head) {
    FILE *file = fopen(STUDENT_FILE, "r");
    if (file == NULL) {
        printf("Student data file not found. Starting with an empty list.\n");
        return;
    }
    StudentNode *current = *head;
    StudentNode *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;

    int roll, busID;
    char name[MAX_NAME_LENGTH];
    
    while (fscanf(file, "%d,%[^,],%d\n", &roll, name, &busID) == 3) {
        StudentNode *newNode = createStudentNode(roll, name);
        if (newNode != NULL) {
            newNode->student.bookedBusID = busID;
            if (*head == NULL) {
                *head = newNode;
            } else {
                StudentNode *temp = *head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = newNode;
            }
        }
    }
    fclose(file);
    printf("Student data loaded from %s.\n", STUDENT_FILE);
}
