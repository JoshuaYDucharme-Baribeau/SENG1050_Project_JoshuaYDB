//src file for code of accepting input of new task information

#include <stdbool.h>
#include <time.h>
#include <stdio.h>
#include <ctype.h>

#include "taskInput.h"
#include "supporting.h"

//get input for name
//note the taskName is not actually modifying the Task struct here, only the stored input of the user
bool getTaskName(char* taskName)
{
	bool dataValidated = false;
	//bool demandInputFlag = true; //loop flag

	char input[NAMELENGTH];

	while (!dataValidated)
	{
		printf("Please enter the name for the task (%d characters max).", NAMELENGTH);


		fgets(input, sizeof(input), stdin);
		//if null
		if (!input || isStringOnlyWhitespace(input))
		{
			//input empty
			printf("\The name may not be blank or empty.\n");
			continue;
		}

		//input is mostly valid, but may need to be scrubbed for unwanted chars
		scrubValidInput(input);
		
		dataValidated = true;
	}


	return dataValidated;
}

//get input for due date
bool getTaskDueDate(time_t* taskDueDate)
{
	bool dataValidated = true;



	return dataValidated;
}

//get input for category -?optional?
bool getTaskCategory(char* taskCategory)
{
	bool dataValidated = false;
	
	char input[CATEGORYLENGTH];

	while (!dataValidated)
	{
		printf("Please enter the category of the task (%d characters max).", CATEGORYLENGTH);


		fgets(input, sizeof(input), stdin);
		//if null or whitespace
		if (!input || isStringOnlyWhitespace(input))
		{
			//input empty
			printf("\The category may not be blank or empty.\n");
			continue;
		}

		//input is mostly valid, but may need to be scrubbed for unwanted chars
		scrubValidInput(input);

		dataValidated = true;
	}


	return dataValidated;
}

//get input for priority
bool getTaskPriority(int* taskPriority)
{
	bool dataValidated = true;



	return dataValidated;
}


//helper functions

//check if a string is all whitespace
bool isStringOnlyWhitespace (const char* stringToCheck)
{
	bool result = true;
	//iterate through string
	while (*stringToCheck)
	{
		if (!isspace)
		{
			result = false;
			break;
		}
		//move pointer
		stringToCheck++;
	}

	return result;

}

//remove and/or replace unwanted characters
//NB: Cannot be used as is for scrubbing a list being loaded from file
void scrubValidInput(char* stringToScrub)
{

	//iterate through the string until the null terminator
	for (int i = 0; stringToScrub[i] != '\0'; i++)
	{
		if (CONDITIONREPLACEWITHSPACE)
		{
			stringToScrub[i] = ' ';
		}
	}
	return;
}
