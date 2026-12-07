//src file for code of accepting input of new task information

#include <stdbool.h>
#include <time.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "taskInput.h"
#include "supporting.h"

//note the task data is not actually modifying the Task struct here or in the following functions, 
// the input of the user is only being stored at the passed pointers so that the caller can either 
// decide to assign all the data to the node or none of it if there was an error

//get input for name
bool getTaskName(char* taskName, size_t buffer_size)
{

	//check null pointer
	if (taskName == NULL)
	{
		return false;
	}

	bool dataValidated = false;
	bool demandInput = true;

	char input[NAMELENGTH];

	while (demandInput)
	{
		if (buffer_size == 0)
		{
			//insufficient memory
			printf("\nMemory error with the task name.\n");
			demandInput = false; //exit loop after continue
			dataValidated = false; //return error with false
			continue;
		}

		printf("\nPlease enter the name for the task (%d characters max): ", NAMELENGTH);
		//if try to get the input, failure needs to return due to error
		if (fgets(input, sizeof(input), stdin) == NULL)
		{
			demandInput = false;
			dataValidated = false;
			continue;
		}

		//consume remaining buffer if any
		consumeRemainingBuffer(input);

		//if only whitespace
		if (isStringOnlyWhitespace(input))
		{
			//input empty
			printf("\nThe name may not be blank or empty.\n");
			
			continue;
		}

		//input is mostly valid, but may need to be scrubbed for unwanted chars
		scrubValidInput(input);
		
		//copy the string (input, which has been scrubbed) to the passed pointer taskName
		snprintf(taskName, buffer_size, "%s", input);

		dataValidated = true;
		demandInput = false;
	}


	return dataValidated;
}

//get input for due date
bool getTaskDueDate(time_t* taskDueDate)
{

	//check null pointer
	if (taskDueDate == NULL)
	{
		return false;
	}

	bool demandInput = true;
	bool dataValidated = false;

	char input[DATESTRINGLENGTH + 1];
	int scannedYear;
	int scannedMonth;
	int scannedDay;
	struct tm calendarDate = { 0 };

	while (demandInput)
	{
		printf("\nPlease enter the due date of the task (YYYY-MM-DD): ");

		//if try to get the input, failure needs to return due to error
		if (fgets(input, sizeof(input), stdin)== NULL)
		{
			demandInput = false;
			dataValidated = false;
			continue;
		}

		//consume remaining buffer if any
		consumeRemainingBuffer(input);

		
		if (isStringOnlyWhitespace(input))
		{
			//input empty
			printf("\nThe date may not be blank or empty.\n");
			continue;
		}
		//if the date input matches format, assign them to temp variables 
		if (sscanf_s(input, "%d-%d-%d", &scannedYear, &scannedMonth, &scannedDay) != 3)
		{
			printf("\nThe date entered was invalid or of invalid format. Use YYYY-MM-DD as the format (including the dashes).\n");
			continue;
		}
		//at this point date matches format so we assign it to a tm date struct to see if we can further validate
		calendarDate.tm_year = scannedYear - 1900; //as we all know, time began in the year 1900, so we adjust to the user's FAKE GREGORIAN year to accommodate them
		calendarDate.tm_mon = scannedMonth - 1; //months index 0 start
		calendarDate.tm_mday = scannedDay; //days were right
		calendarDate.tm_hour = 12; //default to 12th hour in case of dst
		calendarDate.tm_isdst = -1; //daylight savings to autodetect/resolve bc it doesn't matter

		//NB THE DATE NEEDS TO NOW BE VALIDATED AS VALID CALENDAR DATE
		//	convert the tm struct to a temporaty time_t struct
		time_t convertedDate = mktime(&calendarDate);
		//	check if anything we converted is different from what we scanned less the differences
		if (
			convertedDate == (time_t)-1 ||
			calendarDate.tm_year != scannedYear - 1900 ||
			calendarDate.tm_mon != scannedMonth - 1 ||
			calendarDate.tm_mday != scannedDay
			)
		{
			printf("\nThe date entered was not a valid calendar date.\n");
			continue;
		}

		//data fully validated, apply to the passed pointer
		*taskDueDate = convertedDate;
		dataValidated = true;
		demandInput = false;
	}

	return dataValidated;
}

//get input for category
//has a separate function to taskName for future validation differences
bool getTaskCategory(char* taskCategory, size_t buffer_size)
{
	//check null pointer
	if (taskCategory == NULL)
	{
		return false;
	}


	bool demandInput = true;
	bool dataValidated = false;
		
	char input[CATEGORYLENGTH];

	while (demandInput)
	{
		if (buffer_size == 0)
		{
			//insufficient memory
			printf("\nMemory error with the task Category.\n");
			demandInput = false; //exit loop after continue
			dataValidated = false; //return error with false
			continue;
		}

		printf("\nPlease enter the category of the task (%d characters max): ", CATEGORYLENGTH);


		//try to get the input, failure needs to return due to error
		if (fgets(input, sizeof(input), stdin) == NULL)
		{
			demandInput = false;
			dataValidated = false;
			continue;
		}

		//consume remaining buffer if any
		consumeRemainingBuffer(input);

		//if whitespace
		if (isStringOnlyWhitespace(input))
		{
			//input empty
			printf("\nThe category may not be blank or empty.\n");

			continue;
		}

		//input is mostly valid, but may need to be scrubbed for unwanted chars
		scrubValidInput(input);

		//copy the string (input, which has been scrubbed) to the passed pointer taskName
		snprintf(taskCategory, buffer_size, "%s", input);

		dataValidated = true;
		demandInput = false;
	}


	return dataValidated;
}

//get input for priority
bool getTaskPriority(int* taskPriority)
{

	//check null pointer
	if (taskPriority == NULL)
	{
		return false;
	}

	bool demandInput = true;
	bool dataValidated = false;

	char input[8];
	int priority;

	while (demandInput)
	{

		printf("\nPlease enter the priority level of the task (1-100 inclusively): ");


		//if try to get the input, failure needs to return due to error
		if (fgets(input, sizeof(input), stdin) == NULL)
		{
			demandInput = false;
			dataValidated = false;
			continue;
		}

		//if the integer is not scanned, loop
		if (sscanf_s(input, "%d", &priority) != 1)
		{
			printf("\nThe task priority must be an integer from 1 to 100.\n");
			continue;
		}

		//consume remaining buffer if any
		consumeRemainingBuffer(input);

		//if the integer is not within range, loop
		if (priority < 1 || priority > 100)
		{
			printf("\nThe number provided was not a valid integer from 1 to 100.\n");
			continue;
			
		}

		//copy the integer input to the passed pointer integer
		*taskPriority = priority;

		dataValidated = true;
		demandInput = false;
	}
	return dataValidated;
}


//helper functions

void consumeRemainingBuffer(const char* input)
{
	//search for newline
	if (strchr(input, '\n') == NULL)
	{
		//consume remaining buffer if any
		int c;
		while ((c = getchar()) != '\n' && c != EOF) {}
	}
}

//check if a string is all whitespace
bool isStringOnlyWhitespace (const char* stringToCheck)
{
	bool result = true;
	//iterate through string
	while (*stringToCheck)
	{
		//make sure it is an unsigned char when checking if space explicitly
		if (!isspace((unsigned char)*stringToCheck))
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
