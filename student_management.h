// student_management.h

#include "data_structures.h"

StudentNode *createStudentNode(int roll, const char *name);
void addStudent(StudentNode **head, StudentNode *newNode);
int deleteStudent(StudentNode **head, int rollNumber);
Student *searchStudent(StudentNode *head, int rollNumber);
void displayStudents(StudentNode *head);
void saveStudentsToFile(StudentNode *head);
void loadStudentsFromFile(StudentNode **head);