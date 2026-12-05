#include <stdlib.h>
#include <stdbool.h>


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
	
	//allocate memory for the task
	Task* newTask = (Task*)malloc(sizeof(Task));
	if (newTask == NULL)
	{
		printf("\n\nMemory allocation failed :( Emergency exit!");
		printf("Error code: %d\n", errno);
		exit(EXIT_FAILURE);
	}

	//get input for name
	validTaskData = getTaskName(taskName);

	//get input for due date
	validTaskData = getTaskDueDate(&taskDueDate);
	
	//get input for category -?optional?
	validTaskData = getTaskCategory(taskCategory);
	
	//get input for priority
	validTaskData = getTaskPriority(&taskPriority);

	//if all input is valid,
	if (validTaskData)
	{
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

