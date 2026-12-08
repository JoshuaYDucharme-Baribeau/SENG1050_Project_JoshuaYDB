


#include <stdio.h>
#include "userInterface.h"
#include "supporting.h"

//Function: Clear the screen

//Function: Display main menu
void displayMainMenu()
{
	printf
	(
		"\n\nYDbMS - Main Menu:\n"
		"1. Open Existing List\n"
		"2. View tasks\n"
		"3. Sort the list by priority\n"
		"4. Create a Task\n"
		"5. Delete a Task\n"
		"6. Save list to new file\n"
		"9. Exit application\n"
		"\nEnter your choice: "
	);


	return;
}


//function: Display the listSort menu

//print a task
void displayTask(Task* singleTask, int position)
{
	if (position > 0)
	{
		printf("\n#%-3d | (%-3d) | %-10s | %-30s | [%-15s]", position, singleTask->Priority, transformDateToString(singleTask->DueDate), singleTask->Name, singleTask->Category);
	}
	else
	{
		printf("\n(%-3d) | %-10s | %-30s | [%-15s]", singleTask->Priority, transformDateToString(singleTask->DueDate), singleTask->Name, singleTask->Category);
	}
}

//Display the list by Priority

void viewList(TaskList* list)
{
	Task* current = list->Head;
	int position = 1;
	printf("\nPending Tasks:\n"
		   "==============================================================================\n");
	printf("#    |  Pri  | Due Date   | Name                           | Category        |\n");

	while (current != NULL)
	{
		displayTask(current, position);
		current = current->Next;
		position += 1;
	}
	printf("\n\n==============================================================================\n\n");

	return;
}

//helper functions

//convert time_t struct to just a date in string format
char* transformDateToString(time_t dateToFormat)
{
	static char formattedDate[DATESTRINGLENGTH];

	//convert to tm to access strftime
	struct tm* dateAs_tm = localtime(&dateToFormat);
	
	if (dateAs_tm == NULL)
	{
		//conversion failed, clear the data
		formattedDate[0] = '\0';
		return formattedDate;

	}

	//create the string
	if (strftime(formattedDate, sizeof(formattedDate), "%Y-%m-%d", dateAs_tm) == 0)
	{
		//conversion failed, clear the data
		formattedDate[0] = '\0';
	}

	return formattedDate;
}

