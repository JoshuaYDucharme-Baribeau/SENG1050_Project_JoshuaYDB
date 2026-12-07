#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>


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
		//actually assign the data to the task by copying the validated data into the newTask struct
		strcpy_s(newTask->Name, sizeof(newTask->Name), taskName);
		newTask->DueDate = taskDueDate;
		strcpy_s(newTask->Category, sizeof(newTask->Category), taskCategory);
		newTask->Priority = taskPriority;

		//insert at the tail and sort later
		InsertAtTail(head, tail, newTask);

		//sort list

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


/*
 *	FUNCTION	: InsertAtTail
 *	DESCRIPTION	: updates relevant nodes' next and previous pointers to insert the new node at the tail
 *
 *
 *	PARAMETERS	: Task* head	: pointer to the head of the linked list
 *				: Task* tail	: pointer to the tail of the linked list
 *				: Task* newTask	: pointer to the newTask/node that is being inserted
 *
 *
 *	RETURNS		: NOTHING
 */
void InsertAtTail(Task* head, Task* tail, Task* newTask)
{
	//go to tail
	Task* current = tail;

	//if no tasks in list
	if (head == NULL && tail == NULL)
	{
		//new task becomes the head and tail
		head = newTask;
		tail = newTask;

		//update the new node's next and prev pointers to NULL since there are no other nodes
		newTask->Previous = NULL;
		newTask->Next = NULL;
	}
	else
	{
		//update the current node's next pointer to point to the new node
		current->Next = newTask;
		// set the new node's previous pointer to the current node and next pointer to NULL since it is the end of the list
		newTask->Previous = current;
		newTask->Next = NULL;

		//update the list's tail pointer to point to the new node
		tail = newTask;
	}
	return;
}

//delete task




/*
* Function: FreeAllTasks
* Description: frees all tasks in the list
*
* Parameters:	Task* head	: pointer to the head of the linked list
*				Task* tail	: pointer to the tail of the linked list
*
* Returns: void
*/
void FreeAllTasks(Task* head, Task* tail)
{
	Task* current = head;
	while (current != NULL) {
		Task* nextNode = current->Next;
		free(current);
		current = nextNode;
	}
	head = NULL;
	tail = NULL;
}

