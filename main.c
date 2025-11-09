// main.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_structures.h"
#include "student_management.h"
#include "bus_management.h"
#include "booking_queue.h"
#include "attendance_stack.h"

// Helper to clear input buffer after scanf fails
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Forward declarations for menu functions
void freeAllMemory(void);
void runStudentMenu(void);
void runBusMenu(void);
void runBookingMenu(void);
void runAttendanceMenu(void);

void freeAllMemory(void) {
    // 1. Free Student Linked List
    StudentNode *currentS = studentListHead;
    StudentNode *nextS;
    while (currentS != NULL) {
        nextS = currentS->next;
        free(currentS);
        currentS = nextS;
    }
    studentListHead = NULL;

    // 2. Free Waiting Lists (Queue nodes and the Queue structure itself)
    for (int i = 0; i < MAX_BUSES; i++) {
        WaitingQueue *q = buses[i].waitingList;
        if (q) {
            QueueNode *currentQ = q->front;
            QueueNode *nextQ;
            while (currentQ != NULL) {
                nextQ = currentQ->next;
                free(currentQ);
                currentQ = nextQ;
            }
            free(q);
            buses[i].waitingList = NULL;
        }
    }

    // 3. Free Attendance Stack
    StackNode *currentA = dailyAttendance.top;
    StackNode *nextA;
    while (currentA != NULL) {
        nextA = currentA->next;
        free(currentA);
        currentA = nextA;
    }
    dailyAttendance.top = NULL;
}

void runStudentMenu() {
    int choice, roll;
    char name[MAX_NAME_LENGTH];
    Student *s;
    printf("\n--- Student Management ---\n");
    printf("1. Register Student\n");
    printf("2. Delete Student\n");
    printf("3. Search Student\n");
    printf("4. Display All Students\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) { clearInputBuffer(); return; }

    switch (choice) {
        case 1:
            printf("Enter Roll Number: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            if (searchStudent(studentListHead, roll) != NULL) {
                printf("Roll number already exists.\n"); break;
            }
            printf("Enter Name: "); 
            clearInputBuffer();
            if (fgets(name, MAX_NAME_LENGTH, stdin) == NULL) { printf("Input error.\n"); break; }
            name[strcspn(name, "\n")] = 0;
            addStudent(&studentListHead, createStudentNode(roll, name));
            break;
        case 2:
            printf("Enter Roll Number to delete: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            deleteStudent(&studentListHead, roll);
            break;
        case 3:
            printf("Enter Roll Number to search: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            s = searchStudent(studentListHead, roll);
            if (s) {
                printf("Found: Roll: %d, Name: %s, Bus ID: %d\n", s->rollNumber, s->name, s->bookedBusID);
            } else {
                printf("Student not found.\n");
            }
            break;
        case 4: displayStudents(studentListHead); break;
        default: printf("Invalid choice.\n");
    }
}

void runBusMenu() {
    int choice, id, capacity;
    char route[MAX_ROUTE_LENGTH];
    Bus *b;
    printf("\n--- Bus Management ---\n");
    printf("1. Display All Buses\n");
    printf("2. Find Bus\n");
    printf("3. Update Bus Info\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) { clearInputBuffer(); return; }

    switch (choice) {
        case 1: displayBuses(); break;
        case 2:
            printf("Enter Bus ID: "); 
            if (scanf("%d", &id) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            b = findBus(id);
            if (b) {
                printf("Found: ID: %d, Route: %s, Capacity: %d, Booked: %d\n", 
                       b->busID, b->route, b->capacity, b->bookedSeats);
            } else {
                printf("Bus not found.\n");
            }
            break;
        case 3:
            printf("Enter Bus ID to update: "); 
            if (scanf("%d", &id) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            printf("Enter New Route: "); 
            clearInputBuffer();
            if (fgets(route, MAX_ROUTE_LENGTH, stdin) == NULL) { printf("Input error.\n"); break; }
            route[strcspn(route, "\n")] = 0;
            printf("Enter New Capacity: "); 
            if (scanf("%d", &capacity) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            updateBusInfo(id, route, capacity);
            break;
        default: printf("Invalid choice.\n");
    }
}

void runBookingMenu() {
    int choice, roll, busID;
    Bus *bus;
    printf("\n--- Seat Booking & Waiting List ---\n");
    printf("1. Book Seat\n");
    printf("2. Cancel Booking\n");
    printf("3. Display Waiting List for a Bus\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) { clearInputBuffer(); return; }

    switch (choice) {
        case 1:
            printf("Enter Student Roll Number: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            printf("Enter Bus ID to book: "); 
            if (scanf("%d", &busID) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            bookSeat(roll, busID);
            break;
        case 2:
            printf("Enter Student Roll Number: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            printf("Enter Bus ID to cancel from: "); 
            if (scanf("%d", &busID) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            bus = findBus(busID);
            if (bus) {
                cancelBooking(roll, bus);
            } else {
                printf("Bus ID not found.\n");
            }
            break;
        case 3:
            printf("Enter Bus ID to view waiting list: "); 
            if (scanf("%d", &busID) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            bus = findBus(busID);
            if (bus && bus->waitingList) {
                displayWaitingList(bus->waitingList, busID);
            } else {
                printf("Bus ID not found.\n");
            }
            break;
        default: printf("Invalid choice.\n");
    }
}

void runAttendanceMenu() {
    int choice, roll;
    printf("\n--- Attendance Tracking ---\n");
    printf("1. Mark Attendance (Present)\n");
    printf("2. Undo Last Attendance\n");
    printf("3. Display Daily Attendance\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) { clearInputBuffer(); return; }

    switch (choice) {
        case 1:
            printf("Enter Student Roll Number to mark present: "); 
            if (scanf("%d", &roll) != 1) { printf("Invalid input.\n"); clearInputBuffer(); break; }
            if (searchStudent(studentListHead, roll) != NULL) {
                markAttendance(roll);
            } else {
                printf("Roll number not registered.\n");
            }
            break;
        case 2: undoAttendance(); break;
        case 3: displayDailyAttendance(); break;
        default: printf("Invalid choice.\n");
    }
}

int main() {
    printf("School Bus Management System Startup...\n");
    
    // 1. Initialize & Load Data
    loadStudentsFromFile(&studentListHead);
    loadBusesFromFile(); 
    loadWaitingListsFromFile();
    loadAttendance();           

    int choice;
    do {
        printf("\n============================================\n");
        printf("      Bus Management System Main Menu\n");
        printf("============================================\n");
        printf("1. Student Management (Linked List)\n");
        printf("2. Bus Management (Array of Structures)\n");
        printf("3. Seat Booking & Waiting List (Queue)\n");
        printf("4. Attendance Tracking (Stack)\n");
        printf("5. Save All Data & Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer(); 
            continue;
        }

        switch (choice) {
            case 1: runStudentMenu(); break;
            case 2: runBusMenu(); break;
            case 3: runBookingMenu(); break;
            case 4: runAttendanceMenu(); break;
            case 5: 
                printf("Saving data and shutting down...\n");
                saveStudentsToFile(studentListHead);
                saveBusesToFile();
                saveWaitingListsToFile();
                saveAttendance();
                freeAllMemory();
                printf("System shut down successfully. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
