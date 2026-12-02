#pragma once


#include <time.h>

typedef struct Task {
	//task information
	int Priority;
	char* Name;
	char* Category;
	time_t DueDate;

	//node information
	struct Task* Next;
	struct Task* Previous;
}Task;

