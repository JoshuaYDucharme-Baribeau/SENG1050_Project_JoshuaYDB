#pragma once


#include "supporting.h"





void displayMainMenu();


void displayTask(Task* singleTask);

void viewList(TaskList* list);

char* transformDateToString(time_t dateToFormat);

