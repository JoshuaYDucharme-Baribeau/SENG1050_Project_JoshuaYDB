#pragma once


#include <stdbool.h>
#include <time.h>


#define CONDITIONREPLACEWITHSPACE (stringToScrub[i] == ',' || stringToScrub[i] == ';' || stringToScrub[i] == '"' || stringToScrub[i] == '|' || stringToScrub[i] == '\n' || stringToScrub[i] == '\r')

//get input for name
bool getTaskName(char* taskName, size_t buffer_size);

//get input for due date
bool getTaskDueDate(time_t* taskDueDate);

//get input for category
bool getTaskCategory(char* taskCategory, size_t buffer_size);

//get input for priority
bool getTaskPriority(int* taskPriority);



void consumeRemainingBuffer(const char* input);


bool isStringOnlyWhitespace(const char* stringToCheck);




void scrubValidInput(char* stringToScrub);