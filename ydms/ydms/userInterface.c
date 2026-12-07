


#include <stdio.h>
#include "userInterface.h"

//Function: Clear the screen

//Function: Display main menu
void displayMainMenu()
{
	printf
	(
		"\n\nYDbMS - Main Menu:\n"
		"1. \n"
		"2. \n"
		"3. \n"
		"4. \n"
		"5. \n"
		"6. \n"
		"7. \n"
		"\nEnter your choice: "
	);


	return;
}


//function: Display the listSort menu

//print a task
void displayTask(Task* singleTask)
{
	printf("(%-3d) | %10s | %30s [%15s]", singleTask->Priority, transformDateToString(singleTask->DueDate), singleTask->Name, singleTask->Category);
}

//Display the list



//helper functions

//convert time_t struct to just a date in string format

char* transformDateToString(time_t dateToFormat)
{
	char formattedDate[DATESTRINGLENGTH];
	
	strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d", dateToFormat);

	return formattedDate;
}

