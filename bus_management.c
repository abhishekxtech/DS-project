// bus_management.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bus_management.h"
#include "booking_queue.h"

// The array of buses
Bus buses[MAX_BUSES];

// Initializes all buses with default data
void initializeBuses() {
    for (int i = 0; i < MAX_BUSES; i++) {
        buses[i].busID = 101 + i;
        snprintf(buses[i].route, MAX_ROUTE_LENGTH, "Route %d", i + 1);
        buses[i].capacity = MAX_CAPACITY;
        buses[i].bookedSeats = 0;

        // Free any existing waiting list before reinitializing
        if (buses[i].waitingList != NULL) {
            QueueNode *current = buses[i].waitingList->front;
            while (current) {
                QueueNode *next = current->next;
                free(current);
                current = next;
            }
            free(buses[i].waitingList);
            buses[i].waitingList = NULL;
        }

        // Allocate new waiting queue
        buses[i].waitingList = (WaitingQueue *)malloc(sizeof(WaitingQueue));
        if (buses[i].waitingList == NULL) {
            printf("Error: Memory allocation failed for bus %d.\n", buses[i].busID);
            continue;
        }
        initWaitingQueue(buses[i].waitingList);
    }
    printf("Bus array initialized successfully.\n");
}

// Displays all buses by reading from file
void displayBuses() {
    FILE *fp = fopen("buses.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open buses.txt.\n");
        return; 
    }

    printf("\n--- Bus Details ---\n");
    printf("ID   | Route              | Capacity | Booked\n");
    printf("-----|--------------------|----------|--------\n");
    
    int id, capacity, booked;
    char route[MAX_ROUTE_LENGTH];
    
    while (fscanf(fp, "%d,%[^,],%d,%d\n", &id, route, &capacity, &booked) == 4) {
        printf("%-4d | %-18s | %-8d | %-6d\n", id, route, capacity, booked);
    }

    fclose(fp);
    printf("----------------------------------------\n");
}

// Searches for a bus by its ID
Bus *findBus(int busID) {
    for (int i = 0; i < MAX_BUSES; i++) {
        if (buses[i].busID == busID) {
            return &buses[i];
        }
    }
    return NULL;
}

// Updates a bus's route or capacity

int updateBusInfo(int busID, const char *newRoute, int newCapacity) {

    Bus *bus = findBus(busID);
    if (bus == NULL) {
        printf("Bus not found.\n");
        return 0;
    }
        
    strncpy(bus->route, newRoute, MAX_ROUTE_LENGTH - 1);
    bus->route[MAX_ROUTE_LENGTH - 1] = '\0';
    bus->capacity = newCapacity;
    printf("Bus information updated successfully.\n");
    
    saveBusesToFile();  // Save updates
    return 1;
}

// Saves all bus data to file
void saveBusesToFile(void) {
    FILE *fp = fopen("buses.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open buses.txt for writing.\n"); 
        return;
    }

    for (int i = 0; i < MAX_BUSES; i++) {
        fprintf(fp, "%d,%s,%d,%d\n",
                buses[i].busID,
                buses[i].route,
                buses[i].capacity,
                buses[i].bookedSeats);
    }

    fclose(fp);
    printf("Bus data saved successfully.\n");
}

// Loads bus data from file or initializes defaults if not found
void loadBusesFromFile(void) {
    initializeBuses(); 

    FILE *fp = fopen("buses.txt", "r");
    if (fp == NULL) {
        printf("Bus data file not found. Using default bus data.\n");
        saveBusesToFile(); // create a default file
        return;
    }

    int id, capacity, booked;
    char route[MAX_ROUTE_LENGTH];
    int busIndex = 0;

    while (fscanf(fp, "%d,%[^,],%d,%d\n", &id, route, &capacity, &booked) == 4 && busIndex < MAX_BUSES) {
        buses[busIndex].busID = id;
        strncpy(buses[busIndex].route, route, MAX_ROUTE_LENGTH - 1);
        buses[busIndex].route[MAX_ROUTE_LENGTH - 1] = '\0';
        buses[busIndex].capacity = capacity;
        buses[busIndex].bookedSeats = booked;
        busIndex++;
    }

    fclose(fp);
    printf("Bus data loaded successfully.\n");
}
