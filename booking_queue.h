// booking_queue.h

#include "data_structures.h"

void initWaitingQueue(WaitingQueue *q);
void addtoWaitingList(WaitingQueue *q, int studentRollNumber);
int processWaitingList(Bus *bus);
int bookSeat(int rollNumber, int busID);
int cancelBooking(int rollNumber, Bus *bus);
void displayWaitingList(WaitingQueue *q, int busID);
void saveWaitingListsToFile(void);
void loadWaitingListsFromFile(void);