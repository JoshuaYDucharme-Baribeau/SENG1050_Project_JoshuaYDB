#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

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

//load list from file

bool loadList(TaskList* list, char* filePath)
{
	if (list == NULL || filePath == NULL)
	{
		return false;
	}

	//open file in read mode
	FILE* file = fopen(filePath, "r");
	if (file == NULL)
	{
		return false;
	}
	//create a list to load the file's data into
	TaskList loadedList = { NULL, NULL };
	//have an array for each line
	char line[128];

	//until the end of the file
	while (fgets(line, sizeof(line), file) != NULL)
	{
		int priority;
		int year;
		int month;
		int day;
		char name[NAMELENGTH];
		char category[CATEGORYLENGTH];

		//parse: priority, 30chars until the a comma (name), 15 chars until a comma (category), 4 significant ints (Year), dash, 2 significant ints (Month), dash, 2 significant ints (day)
		int dataPieces = sscanf_s(
			line,
			"%d,%30[^,],%15[^,],%4d-%2d-%2d",
			&priority,
			name, (unsigned)sizeof(name),
			category, (unsigned)sizeof(category),
			&year,
			&month,
			&day);

		//make sure each line read parsed six pieces of data and the priority is valid
		if (dataPieces != 6 || priority < 1 || priority > 100)
		{
			//if not, close and free what has been loaded
			fclose(file);
			FreeAllTasks(&loadedList);
			return false;
		}


		//assign the parsed date data to a tm struct

		struct tm calendarDate = { 0 };
		calendarDate.tm_year = year - 1900;
		calendarDate.tm_mon = month - 1;
		calendarDate.tm_mday = day;
		calendarDate.tm_hour = 12; //assume 12th hour
		calendarDate.tm_isdst = -1; //dst set to auto

		//convert the tm struct to a time_t and make sure they line up
		time_t dueDate = mktime(&calendarDate);
		if (dueDate == (time_t)-1 ||
			calendarDate.tm_year != year - 1900 ||
			calendarDate.tm_mon != month - 1 ||
			calendarDate.tm_mday != day)
		{
			//if it failed, close and free what's loaded
			fclose(file);
			FreeAllTasks(&loadedList);
			return false;
		}

		//the data is valid by this point, allocate and asssign to a task
		Task* newTask = malloc(sizeof(Task));
		if (newTask == NULL)
		{
			fclose(file);
			FreeAllTasks(&loadedList);
			return false;
		}

		//insert the parsed data into the new task
		newTask->Priority = priority;
		strcpy_s(newTask->Name, sizeof(newTask->Name), name);
		strcpy_s(newTask->Category, sizeof(newTask->Category), category);
		newTask->DueDate = dueDate;

		//insert the task in the list
		InsertAtTail(&loadedList, newTask);
	}

	//close the file, but return if it fails
	if (ferror(file) || fclose(file) != 0)
	{
		FreeAllTasks(&loadedList);
		return false;
	}

	//free whatever was in the list and store the newly loaded list
	FreeAllTasks(list);
	*list = loadedList;
	return true;

}
