

#include "listSort.h"

//listSort Menu control
//returns from here should return the user to the main menu





//function to sort items by category (alphabetical order)
// this should be some kind of modified bubble sort

//function to sort items by date

//function to sort items by priority (insertion sort)
//	rearranging the list but we only have to update the head and tail after sorting
void sortPriority(TaskList* list)
{

	if (list == NULL || list->Head == NULL || list->Head->Next == NULL)
	{
		//cannot sort the messed up list
		return;
	}

	Task* sortedHead = NULL;
	Task* current = list->Head;

	while (current != NULL)
	{
		//store the next unsorted task
		Task* nextToSort = current->Next;

		//clear the curren't next and prvious (this is the equivalent of storing in a temporary variable for insertion sort
		current->Next = NULL;
		current->Previous = NULL;

		//insert into the sorted list immediately if this is the first item in the sorted list
		if (sortedHead == NULL)
		{
			sortedHead = current;
		}
		else if(current->Priority < sortedHead->Priority)
		{
			//if the current has the highest priority (LOWEST NUMBER) so far, put at the head
			current->Next = sortedHead;
			sortedHead->Previous = current;
			sortedHead = current; //update the head of the sorted list
		}
		else
		{
			//find where to insert, this is our second factor of order N, making it n to the power of 2
			Task* searchPointer = sortedHead;

			//move the search pointer until the the task we are trying to sort (current)'s priority
			//	is equal or larger than the searchPointer's task's priority
			while (searchPointer->Next != NULL && searchPointer->Next->Priority <= current->Priority)
			{
				searchPointer = searchPointer->Next;
			}

			//this is where to insert
			//	insert current after the search pointer
			current->Next = searchPointer->Next; 
			current->Previous = searchPointer;

			//make sure whatever is after current (if there is a task there) is now pointing to current as their previous
			if (searchPointer->Next != NULL)
			{
				searchPointer->Next->Previous = current;
			}

			searchPointer->Next = current;
		}

		//sort the next one!
		current = nextToSort;
	}

	//after everything is sorted, change the actual head to the new sorted head
	list->Head = sortedHead;

	//and find the tail by walking
	Task* newTail = sortedHead;
	while (newTail->Next != NULL)
	{
		newTail = newTail->Next;
	}

	//update the actual tail
	list->Tail = newTail;
}







