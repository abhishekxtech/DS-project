// bus_management.h
#ifndef BUS_MANAGEMENT_H
#define BUS_MANAGEMENT_H

#include "data_structures.h"

// Initializes all buses with default values
void initializeBuses(void);

// Displays all bus details from the file
void displayBuses(void);

// Finds a bus by its ID and returns a pointer to it
Bus *findBus(int busID);

// Updates route and capacity of a given bus
int updateBusInfo(int busID, const char *newRoute, int newCapacity);


// Saves all bus data to buses.txt
void saveBusesToFile(void);

// Loads bus data from buses.txt or initializes defaults
void loadBusesFromFile(void);

#endif // BUS_MANAGEMENT_H
