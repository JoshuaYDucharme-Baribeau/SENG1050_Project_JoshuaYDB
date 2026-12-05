#pragma once


#include <time.h>


#define NAMELENGTH 31
#define CATEGORYLENGTH 16
#define DATESTRINGLENGTH 11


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



