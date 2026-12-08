#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>


#include "supporting.h"
#include "taskInput.h"
#include "userInterface.h"
#include "listSort.h"


//parse the date input
//function for parsing the date input
//returns nothing but modifies the passed Task's date



//createTask
bool CreateTaskNode(TaskList* list)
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
	if (validTaskData && list != NULL)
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
		InsertAtTail(list, newTask);

		//sort list
		sortPriority(list);

		//print successful message
		printf("Your task was saved as follows:\n");
		displayTask(newTask, -1);
		return true;
	}
	else
	{
		printf("Sorry, there was an error creating the task with the provided data.");
	}

	return false;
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
void InsertAtTail(TaskList* list, Task* newTask)
{
	if (list == NULL || newTask == NULL)
	{
		return;
	}

	newTask->Next = NULL;

	//if no tasks are in the list
	if (list->Head == NULL)
	{
		//new task becomes the head and tail
		newTask->Previous = NULL;
		list->Head = newTask;
		list->Tail = newTask;
	}
	else
	{
		//update the current node's next pointer to point to the new node
		list->Tail->Next = newTask;
		// set the new node's previous pointer to the current node and next pointer to NULL since it is the end of the list
		newTask->Previous = list->Tail;

		//update the list's tail pointer to point to the new node
		list->Tail = newTask;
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
void FreeAllTasks(TaskList* list)
{
	if (list == NULL)
	{
		return;
	}

	Task* current = list->Head;
	while (current != NULL) {
		Task* nextNode = current->Next;
		free(current);
		current = nextNode;
	}
	list->Head = NULL;
	list->Tail = NULL;
}


bool deleteTask(TaskList* list)
{
	if (list == NULL || list->Head == NULL)
	{
		printf("\nThere are no tasks to delete.\n");
		return false;
	}

	//Display the tasks before asking which position to delete.
	viewList(list);

	char input[16];
	int position;

	printf("Enter the task number to delete: ");
	if (fgets(input, sizeof(input), stdin) == NULL ||
		sscanf_s(input, "%d", &position) != 1 ||
		position < 1)
	{
		printf("\nInvalid task number.\n");
		return false;
	}

	//walk through the list until the current position reaches the task to delete
	Task* taskToDelete = list->Head;
	int currentPosition = 1;

	while (taskToDelete != NULL && currentPosition < position)
	{
		taskToDelete = taskToDelete->Next;
		currentPosition++;
	}

	if (taskToDelete == NULL)
	{
		printf("\nNo task exists at position %d.\n", position);
		return false;
	}

	//if the task to delete isn't the head
	if (taskToDelete->Previous != NULL)
	{
		//update the doomed task's Previous Task's Next pointer to point to the doomed task's next task
		taskToDelete->Previous->Next = taskToDelete->Next;
	}
	else
	{
		//otherwise update the head of the list to be the next task
		list->Head = taskToDelete->Next;
	}

	//if the doomed task is the tail
	if (taskToDelete->Next != NULL)
	{
		//update the doomed task's Next Task's Previous pointer to point to the doomed task's previous task
		taskToDelete->Next->Previous = taskToDelete->Previous;
	}
	else
	{
		//otherwise update the tail of the list to be the dommed task's previous task
		list->Tail = taskToDelete->Previous;
	}
	//free/delete the doomed task!
	free(taskToDelete);
	printf("\nTask %d was deleted successfully.\n", position);
	return true;
}
