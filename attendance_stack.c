// attendance_stack.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "attendance_stack.h"
#include "student_management.h" // Needed for searchStudent

AttendanceStack dailyAttendance;
const char *ATTENDANCE_FILE = "attendance.txt";

void initializeAttendanceStack(void) {
    while (dailyAttendance.top != NULL) {
        StackNode *temp = dailyAttendance.top;
        dailyAttendance.top = dailyAttendance.top->next;
        free(temp);
    }
    dailyAttendance.top = NULL;

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(dailyAttendance.date, sizeof(dailyAttendance.date), "%Y-%m-%d", tm);
}

void markAttendance(int studentRollNumber) {
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        perror("Memory allocation failed for StackNode");
        return;
    }
    newNode->studentRollNumber = studentRollNumber;
    newNode->next = dailyAttendance.top;
    dailyAttendance.top = newNode;
    printf("Roll %d marked present.\n", studentRollNumber);
}

int undoAttendance(void) {
    if (dailyAttendance.top == NULL) {
        printf("Attendance stack is empty. Nothing to undo.\n");
        return 0;
    }

    StackNode *temp = dailyAttendance.top;
    int roll = temp->studentRollNumber;
    dailyAttendance.top = dailyAttendance.top->next;
    free(temp);

    printf("Attendance for Roll %d undone.\n", roll);
    return roll;
}

void displayDailyAttendance(void) {
    printf("\n--- Daily Attendance for %s (Last marked first) ---\n", dailyAttendance.date);
    StackNode *current = dailyAttendance.top;
    if (current == NULL) {
        printf("No attendance records for today.\n");
        return;
    }

    int count = 0;
    while (current != NULL) {
        printf("Roll: %d\n", current->studentRollNumber);
        current = current->next;
        count++;
    }
    printf("Total students present: %d\n", count);
    printf("--------------------------------------------------\n");
}

void saveAttendance(void) {
    FILE *file = fopen(ATTENDANCE_FILE, "w");
    if (file == NULL) {
        perror("Error opening attendance file for writing");
        return;
    }

    fprintf(file, "%s\n", dailyAttendance.date);

    StackNode *current = dailyAttendance.top;
    while (current != NULL) {
        fprintf(file, "%d\n", current->studentRollNumber);
        current = current->next;
    }

    fclose(file);
    printf("Attendance data saved to %s.\n", ATTENDANCE_FILE);
}

void loadAttendance(void) {
    FILE *file = fopen(ATTENDANCE_FILE, "r");
    if (file == NULL) {
        printf("Attendance data file not found. Starting fresh.\n");
        initializeAttendanceStack();
        return;
    }

    while (dailyAttendance.top != NULL) {
        StackNode *temp = dailyAttendance.top;
        dailyAttendance.top = dailyAttendance.top->next;
        free(temp);
    }

    if (fscanf(file, "%s\n", dailyAttendance.date) != 1) {
        fclose(file);
        initializeAttendanceStack();
        return;
    }

    int roll;
    int rolls[1000];
    int count = 0;

    while (fscanf(file, "%d\n", &roll) == 1 && count < 1000) {
        rolls[count++] = roll;
    }
    
    for (int i = count - 1; i >= 0; i--) {
        if (searchStudent(studentListHead, rolls[i]) != NULL) {
            StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
            if (newNode) {
                newNode->studentRollNumber = rolls[i];
                newNode->next = dailyAttendance.top;
                dailyAttendance.top = newNode;
            }
        }
    }

    fclose(file);
    printf("Attendance data loaded for %s from %s.\n", dailyAttendance.date, ATTENDANCE_FILE);
}
