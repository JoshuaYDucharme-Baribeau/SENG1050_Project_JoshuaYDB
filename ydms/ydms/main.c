
#include <stdio.h>

#include "run.h"

//main entry for the program

#include <stdio.h>

int main(int argc, char *argv[])
{
	
	if (argc == 1)
	{
		//handle no existing list
		runApp(NULL);
	}
	//if there is an extra argument
	else if (argc == 2)
	{
		//handle argument for existing list
		runApp(argv[2]);
	}
	else
	{
		printf("Incorrect use of program. Use \"ydbms.exe\" to start the program without a list.");
	}

	//handle no argument (should just show the menu, allows the user to create a list)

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

}