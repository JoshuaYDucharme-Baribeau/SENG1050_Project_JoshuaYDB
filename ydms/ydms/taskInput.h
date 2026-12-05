#pragma once


#include <stdbool.h>
#include <time.h>


#define CONDITIONREPLACEWITHSPACE (stringToScrub[i] == ',' || stringToScrub == ';' || stringToScrub[i] == '\"' || stringToScrub == '|' || stringToScrub == "\n" || stringToScrub == "\r")

//get input for name
bool getTaskName(char* taskName);

//get input for due date
bool getTaskDueDate(time_t* taskDueDate);

//get input for category -?optional?
bool getTaskCategory(char* taskCategory);

//get input for priority
bool getTaskPriority(int* taskPriority);