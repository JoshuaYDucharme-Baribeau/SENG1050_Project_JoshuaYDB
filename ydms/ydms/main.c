
#include <stdio.h>

#include "run.h"

//main entry for the program


int main(int argc, char *argv[])
{
	
	if (argc == 1)
	{
		//handle no argument (should just show the menu, allows the user to create a list)
		//handle no existing list
		runApp(NULL);
	}
	//if there is an extra argument
	else if (argc == 2)
	{
		//handle argument for existing list
		runApp(argv[1]);
	}
	else
	{
		//more than 3 arguments
		printf("Incorrect use of program. Use \"ydbms.exe\" to start the program without a list.");
	}



	//menu control logic

	//switch case
	
		//Create a new list

		//Open Existing list from file

		//View list

		//Sort list
			//shows the listSort menu (see listSort.c)

		//Create a task

		//save list to file

		//save list (existing file specified)

		//delete a task

		//

		//exit application
		// !! should prompt the user to save or save automatically if possible

}