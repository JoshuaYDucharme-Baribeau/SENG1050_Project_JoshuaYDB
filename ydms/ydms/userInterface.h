#pragma once


#include "supporting.h"





void displayMainMenu();


void displayTask(Task* singleTask);

void ViewByPriority(TaskList* list);

char* transformDateToString(time_t dateToFormat);

