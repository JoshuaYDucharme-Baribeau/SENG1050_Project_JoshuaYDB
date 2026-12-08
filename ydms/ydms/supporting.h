#pragma once


#include <stdbool.h>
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


typedef struct TaskList {
	Task* Head;
	Task* Tail;
}TaskList;


bool CreateTaskNode(TaskList* list);

void InsertAtTail(TaskList* list, Task* newTask);

void FreeAllTasks(TaskList* list);

bool deleteTask(TaskList* list);
