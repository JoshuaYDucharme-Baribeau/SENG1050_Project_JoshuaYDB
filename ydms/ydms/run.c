
#include <stdio.h>
#include <stdbool.h>


#include "run.h"
#include "userInterface.h"

//runs the main application

int runApp(char *filePath)
{
	bool running = true; //main app's loop flag
	char input[32];
	int choice = 0;
	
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
	while (running)
	{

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


		switch (choice)
		{
			case 1:
				//foo
				printf("chose %d", choice);
				break;
			case 2:
				//foo
				printf("chose %d", choice);
				break;
			case 3:
				//foo
				printf("chose %d", choice);
				break;
			case 4:
				//foo
				printf("chose %d", choice);
				break;
			case 5:
				//foo
				printf("chose %d", choice);
				break;
			case 6:
				//foo
				printf("chose %d", choice);
				break;
			case 9:
				//foo
				printf("chose %d, exiting", choice);
				
				//free any dynamically allocated memory

				printf("\nMemory freed.");
				running = false; //switch the flag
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