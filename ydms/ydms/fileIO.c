#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "supporting.h"
#include "userInterface.h"
#include "fileIO.h"



//file IO functions


//save the list to a new file file
//	should save to the specified location


//save list to current file (calls [save to new file] function if there is an error or no specified save path
//	NOTE this could be used to save automatically pending instructor approval and design modifications

//open a file and load the list

//need a function to scrub any delimiters from the data for a csv
//	"  - can be escaped by doubling ""
//	, - any piece of data with a comma can be enclosed with quotes
//	\n and \r - anything piece of data that includes these should be enclosed in quotes



//save the list to a csv file, assumes it is sorted by priority

bool saveList(TaskList* list, char* filePath)
{
	if (list == NULL || filePath == NULL)
	{
		return false;
	}

	//overwrite the file
	FILE* file = fopen(filePath, "w");
	if (file == NULL)
	{
		return false;
	}


	Task* current = list->Head;

	while (current != NULL)
	{
		
		//turn the task data into a delimited string and append to the file
		if (
			fprintf(file, "%d,%s,%s,%s\n",
				current->Priority,
				current->Name,
				current->Category,
				transformDateToString(current->DueDate))
			< 0
			)//if the writing fails
		{
			fclose(file);
			return false;
		}


		//move along
		current = current->Next;
	}

	//no need for column headers since we are saving and opening files we made 
	//(Priority, Name, Category, Due Date)

	if (fclose(file) != 0)
	{
		return false;
	}
	return true;
}

//	
