// booking_queue.c

#include <stdio.h>
#include <stdlib.h>
#include "booking_queue.h"
#include "student_management.h" // For searchStudent
#include "bus_management.h"     // For findBus

const char *WAITING_LIST_FILE = "waiting_list.txt";

// Helper for loading (no console prints)
static void silentAddtoWaitingList(WaitingQueue *q, int studentRollNumber) {
    if (!q) return;

    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (newNode == NULL) return;

    newNode->studentRollNumber = studentRollNumber;
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->count++;
}

void initWaitingQueue(WaitingQueue *q) {
    if (q) {
        q->front = q->rear = NULL;
        q->count = 0;
    }
}

void addtoWaitingList(WaitingQueue *q, int studentRollNumber) {
    silentAddtoWaitingList(q, studentRollNumber);
    printf("Roll %d added to the waiting list.\n", studentRollNumber);
}

int processWaitingList(Bus *bus) {
    WaitingQueue *q = bus->waitingList;
    if (!q || q->front == NULL || bus->bookedSeats >= bus->capacity) {
        return 0;
    }

    QueueNode *temp = q->front;
    int rollNumber = temp->studentRollNumber;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->count--;

    Student *student = searchStudent(studentListHead, rollNumber);
    if (student && student->bookedBusID == 0) {
        student->bookedBusID = bus->busID;
        bus->bookedSeats++;
        printf("Roll %d processed from waiting list and booked on Bus %d.\n",
               rollNumber, bus->busID);
        return 1;
    } else {
        printf("Roll %d from waiting list skipped (not found or already booked).\n", rollNumber);
        if (bus->bookedSeats < bus->capacity) {
            return processWaitingList(bus);
        }
        return 0;
    }
}

int bookSeat(int rollNumber, int busID) {
    Student *student = searchStudent(studentListHead, rollNumber);
    Bus *bus = findBus(busID);

    if (!student || !bus) {
        printf("Invalid Roll Number or Bus ID.\n");
        return 0;
    }
    if (student->bookedBusID != 0) {
        printf("Student (Roll %d) already has a booking on Bus %d.\n", rollNumber, student->bookedBusID);
        return 0;
    }

    if (bus->bookedSeats < bus->capacity) {
        student->bookedBusID = busID;
        bus->bookedSeats++;
        printf("Seat booked for Roll %d on Bus %d (%d/%d seats filled).\n",
               rollNumber, busID, bus->bookedSeats, bus->capacity);
        return 1;
    } else {
        printf("Bus %d is full. Adding Roll %d to waiting list.\n", busID, rollNumber);
        addtoWaitingList(bus->waitingList, rollNumber);
        return 0;
    }
}

int cancelBooking(int rollNumber, Bus *bus) {
    Student *student = searchStudent(studentListHead, rollNumber);
    if (!student || student->bookedBusID != bus->busID) {
        printf("Student Roll %d is not booked on Bus %d.\n", rollNumber, bus->busID);
        return 0;
    }

    student->bookedBusID = 0;
    bus->bookedSeats--;
    printf("Booking for Roll %d on Bus %d cancelled.\n", rollNumber, bus->busID);

    if (bus->bookedSeats < bus->capacity) {
        processWaitingList(bus);
    }
    return 1;
}

void displayWaitingList(WaitingQueue *q, int busID) {
    if (!q || q->front == NULL) {
        printf("Bus %d waiting list is empty.\n", busID);
        return;
    }
    printf("--- Bus %d Waiting List (%d students) ---\n", busID, q->count);
    QueueNode *current = q->front;
    int position = 1;
    while (current != NULL) {
        printf("%d. Roll: %d\n", position++, current->studentRollNumber);
        current = current->next;
    }
    printf("--------------------------------------\n");
}

void saveWaitingListsToFile(void) {
    FILE *file = fopen(WAITING_LIST_FILE, "w");
    if (file == NULL) {
        perror("Error opening waiting list file for writing");
        return;
    }

    for (int i = 0; i < MAX_BUSES; i++) {
        Bus *bus = &buses[i];
        if (bus->waitingList) {
            QueueNode *current = bus->waitingList->front;
            while (current != NULL) {
                fprintf(file, "%d,%d\n", bus->busID, current->studentRollNumber);
                current = current->next;
            }
        }
    }

    fclose(file);
    printf("Waiting list data saved to %s.\n", WAITING_LIST_FILE);
}

void loadWaitingListsFromFile(void) {
    FILE *file = fopen(WAITING_LIST_FILE, "r");
    if (file == NULL) {
        printf("Waiting list data file not found.\n");
        return;
    }

    int busID, rollNumber;
    while (fscanf(file, "%d,%d\n", &busID, &rollNumber) == 2) {
        Bus *bus = findBus(busID);
        Student *student = searchStudent(studentListHead, rollNumber);
        if (bus && bus->waitingList && student && student->bookedBusID == 0) {
            silentAddtoWaitingList(bus->waitingList, rollNumber);
        }
    }

    fclose(file);
    printf("Waiting list data loaded from %s.\n", WAITING_LIST_FILE);
}
