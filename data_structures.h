// data_structures.h

#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H

#define MAX_NAME_LENGTH 50
#define MAX_ROUTE_LENGTH 50
#define MAX_BUSES 5
#define MAX_CAPACITY 20

// --- Student Management (Linked List) ---
typedef struct Student {
    int rollNumber;
    char name[MAX_NAME_LENGTH];
    int bookedBusID; // 0 if not booked
} Student;

typedef struct StudentNode {
    Student student;
    struct StudentNode *next;
} StudentNode;

// --- Seat Booking & Waiting List (Queue) ---
typedef struct QueueNode {
    int studentRollNumber;
    struct QueueNode *next;
} QueueNode;

typedef struct WaitingQueue {
    QueueNode *front;
    QueueNode *rear;
    int count;
} WaitingQueue;

// --- Bus Management (Array of Structures) ---
typedef struct Bus {
    int busID;
    char route[MAX_ROUTE_LENGTH];
    int capacity;
    int bookedSeats;
    WaitingQueue *waitingList; // Pointer to the Waiting List Queue for this bus
} Bus;

// --- Attendance Tracking (Stack) ---
typedef struct StackNode {
    int studentRollNumber;
    struct StackNode *next;
} StackNode;

typedef struct AttendanceStack {
    StackNode *top;
    char date[11]; // YYYY-MM-DD
} AttendanceStack;

// Global variables (External linkage is assumed)
extern StudentNode *studentListHead;
extern Bus buses[MAX_BUSES];
extern AttendanceStack dailyAttendance;

// File Names
extern const char *STUDENT_FILE;
extern const char *BUS_FILE;
extern const char *WAITING_LIST_FILE;
extern const char *ATTENDANCE_FILE;

#endif // DATA_STRUCTURES_H