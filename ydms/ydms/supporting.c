#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>


#include "supporting.h"
#include "taskInput.h"
#include "userInterface.h"



//parse the date input
//function for parsing the date input
//returns nothing but modifies the passed Task's date



//createTask
void CreateTaskNode(Task* head, Task* tail)
{
	bool validTaskData = true;

	int taskPriority;
	char taskName[NAMELENGTH];
	char taskCategory[CATEGORYLENGTH];
	time_t taskDueDate;
	

	//get input for name, due date, category, priority and only valid if all return a success
	validTaskData = 
		getTaskName(taskName, sizeof(taskName)) &&
		getTaskDueDate(&taskDueDate) &&
		getTaskCategory(taskCategory, sizeof(taskCategory)) &&
		getTaskPriority(&taskPriority);

	//if all input is valid,
	if (validTaskData)
	{
		//allocate memory for the task
		Task* newTask = (Task*)malloc(sizeof(Task));
		if (newTask == NULL)
		{
			printf("\n\nMemory allocation failed, exiting!");
			printf("Error code: %d\n", errno);
			exit(EXIT_FAILURE);
		}
		//actually assign the data to the task
		

		//decide where to insert and update the next and previous tasks and head/tail as required


		//print successful message
		printf("Your task was saved as follows:\n");
		displayTask(newTask);
	}
	else
	{
		printf("Sorry, there was an error creating the task with the provided data.");
	}

	return;
}


//insert task


//delete task


//

