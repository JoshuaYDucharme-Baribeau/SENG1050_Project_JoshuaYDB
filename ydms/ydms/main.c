
#include <stdio.h>
#include <stdlib.h>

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
		fprintf(stderr, "Incorrect use of program. Use \"ydbms.exe\" to start the program without an existing list.\n");
		return EXIT_FAILURE;
	}
}