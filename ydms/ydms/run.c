
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


#include "run.h"
#include "userInterface.h"
#include "supporting.h"
#include "fileIO.h"
#include "listSort.h"

//runs the main application

int runApp(char *filePath)
{
	//app control
	bool appRunning = true; //main app's loop flag
	char input[32];
	int choice = 0;
	
	//list initialized as empty
	TaskList list = { NULL, NULL };
	char currentFilePath[260] = "";
	bool validatedFilePath = false;
	
	//if there is a nonnull filepath argument
	if (filePath != NULL)
	{
		if (loadList(&list, filePath))
		{
			if (strcpy_s(currentFilePath, sizeof(currentFilePath), filePath) == 0)
			{
				validatedFilePath = true;
				printf("\nThe specified list at '%s' has been loaded successfully.", currentFilePath);
			}
			}
		else
		{
			printf("\nNB: The file could not be loaded. An empty list has been initialized.\n");
		}
	}

	//proceed with the rest of the app loop
	while (appRunning)
	{

		//menu control logic
		displayMainMenu();

		if (fgets(input, sizeof(input), stdin) == NULL)
		{
			printf("\nError reading input.\n");
			break;
		}

		if (sscanf_s(input, "%d", &choice) != 1)
		{
			printf("\nInvalid input. Please enter a number from the listed menu.\n");

			//clear bufffer if it has overflown
			if (strchr(input, '\n') == NULL)
			{
				int c;
				while ((c = getchar()) != '\n' && c != EOF) {}
			}

			continue;
		}


		//switch case
	
		switch (choice)
		{
			//Open Existing list from file
			case 1:
				{
					char newPath[260];

					printf("\nEnter the full path of the file you wish to load a list from: ");
					if (fgets(newPath, sizeof(newPath), stdin) == NULL)
					{
						printf("\nCould not read the file path.\n");
						break;
					}

					//remove trailing newlines or line carriages and replace with a terminator
					newPath[strcspn(newPath, "\r\n")] = '\0';

					if (newPath[0] == '\0')
					{
						printf("\nThe file path cannot be empty.\n");
						break;
					}

					if (loadList(&list, newPath))
					{
						if (strcpy_s(currentFilePath, sizeof(currentFilePath), newPath) == 0)
						{
							validatedFilePath = true;
							printf("\nThe specified list at '%s' has been loaded successfully.", currentFilePath);
						}
						else
						{
							printf("\nThe list loaded, but its file path could not be stored.\n");
						}
					}
					else
					{
						printf("\nNB: The file could not be loaded. The current list was unchanged.\n");
					}
				}
				break;

			//View list
			case 2:
				//foo
				viewList(&list);
				break;

			//Sort list
			case 3:
				sortPriority(&list);
				break;

			//Create a task
			case 4:
				if (CreateTaskNode(&list) && validatedFilePath)
				{
					if (!saveList(&list, currentFilePath))
					{
						printf("\nThe task was created, but the list could not be autosaved.\n");
					}
				}
				break;

			//delete a task
			case 5:
				if (deleteTask(&list) && validatedFilePath)
				{
					if (!saveList(&list, currentFilePath))
					{
						printf("\nThe task was deleted, but the list could not be autosaved.\n");
					}
				}
				break;

			//save list to file
			case 6:
				{
					char newPath[260];

					printf("\nEnter the full path of the file you wish to save the list to: ");
					if (fgets(newPath, sizeof(newPath), stdin) == NULL)
					{
						printf("\nCould not read the file path.\n");
						break;
					}

					//remove trailing newlines or line carriages and replace with a terminator
					newPath[strcspn(newPath, "\r\n")] = '\0';

					if (newPath[0] == '\0')
					{
						printf("\nThe file path cannot be empty.\n");
						break;
					}

					if (saveList(&list, newPath))
					{
						if (strcpy_s(currentFilePath, sizeof(currentFilePath), newPath) == 0)
						{
							validatedFilePath = true;
							printf("\nThe task list was saved successfully to '%s'.\n", currentFilePath);
						}
						else
						{
							printf("\nThe task list was saved, but its file path could not be stored.\n");
						}
					}
					else
					{
						printf("\nThe task list could not be saved to '%s'.\n", newPath);
					}
				}
				break;

			//exit application
			//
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