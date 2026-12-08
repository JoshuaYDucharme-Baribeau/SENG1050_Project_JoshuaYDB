
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


#include "run.h"
#include "userInterface.h"
#include "supporting.h"
#include "fileIO.h"

//runs the main application

int runApp(char *filePath)
{
	//app control
	bool appRunning = true; //main app's loop flag
	char input[32];
	int choice = 0;
	
	//list initialized as empty
	TaskList list = { NULL, NULL };
	
	//if there is a nonnull filepath argument
	if (filePath != NULL)
	{
		if (initializeExistingList(filePath))
		{
			printf("\nThe specified list at '%s' has been loaded successfully.", filePath);
		}
		else
		{
			//move error print to the initialize function for specific error message and remove this else block
			printf("\nNB: The file could not be loaded. An empty list has been initialized.");
		}
	}

	//proceed with the rest of the app loop
	while (appRunning)
	{

		//menu control logic
		displayMainMenu();

		fgets(input, sizeof(input), stdin);

		if (sscanf_s(input, "%d", &choice) != 1)
		{
			printf("\nInvalid input. Please enter a number from the listed menu.\n");
			//clear buffer
			int c;
			while((c = getchar()) != '\n' && c != EOF){}

			continue;
		}


		//switch case
	
		switch (choice)
		{
			//Create a new list
			case 1:
				//foo
				printf("Chose %d", choice);
				break;
			
			//Open Existing list from file
			case 2:
				//foo
				printf("Chose %d", choice);
				break;

			//View list
			case 3:
				//foo
				printf("Chose %d", choice);
				ViewByPriority(&list);
				break;

			//Sort list
				//shows the listSort menu (see listSort.c)
			case 4:
				//foo
				printf("Chose %d", choice);
				break;

			//Create a task
			case 5:
				//foo
				CreateTaskNode(&list);
				saveList(&list, filePath);
				break;

			//delete a task
			case 6:
				//foo
				printf("Chose %d", choice);
				break;

			//save list to file
			case 7:
				//foo
				printf("Chose %d", choice);
				break;

			//exit application
			// !! should prompt the user to save or save automatically if possible
			case 9:
				//foo
				printf("Chose %d, exiting", choice);
				
				//free any dynamically allocated memory
				FreeAllTasks(&list);

				printf("\nMemory freed.");
				appRunning = false; //switch the flag
				break;
			default:
				//invalid
				printf("\nInvalid choice. Please enter a number from the listed menu.\n");
		}


	}





	return 0;
}


bool initializeExistingList(char* filePath)
{
	bool result = false;
	
	//check if the path exists and or is accessible (return false result if unsuccessful)
		//printf("\nNB: The file could not be found. An empty list has been initialized.");

	//attempt to load from said path 
		//printf("\nNB: The file could not be found. An empty list has been initialized.");

	return result;
}