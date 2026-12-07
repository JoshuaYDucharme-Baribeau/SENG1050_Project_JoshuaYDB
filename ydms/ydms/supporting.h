#pragma once


#include <time.h>


#define NAMELENGTH 31
#define CATEGORYLENGTH 16
#define DATESTRINGLENGTH 11


typedef struct Task {
	//task information
	int Priority;
	char Name[NAMELENGTH];
	char Category[CATEGORYLENGTH];
	time_t DueDate;

	//node information
	struct Task* Next;
	struct Task* Previous;
}Task;


void CreateTaskNode(Task* head, Task* tail);

void InsertAtTail(Task* head, Task* tail, Task* newTask);

void FreeAllTasks(Task* head, Task* tail);
