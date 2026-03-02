/****************************************************************************
 File name:  	pqdriverpublic.c
 Author:     	chadd williams
 Date:       	June 8, 2022
 Class:			 	CS 300
 Assignment:	Priority Queue
 Purpose:			Basic PQ functionality
 ****************************************************************************/

#include "../include/pqueue.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

/****************************************************************************
 Function: 	 	success

 Description: print a success message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void success (char * szStr)
{
	printf ("SUCCESS: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	failure

 Description: print a failure message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void failure (char * szStr)
{
	printf ("FAILURE: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	assert

 Description: if the expression is true, assert success; otherwise, assert
 	 	 	 	 	 	 	failure

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void assert (bool bExpression, char *pTrue, char *pFalse)
{
	if (bExpression)
	{
		success (pTrue);
	}
	else
	{
		failure (pFalse);
	}
}

/****************************************************************************
 Function: 	 	main

 Description: test all the functionality of the list

 Parameters:	none
 Returned:	 	none
 ****************************************************************************/

int main ()
{
	PriorityQueue sThePQ;
	int dataValue, priorityValue;
	int i;
	const int MAX_ITEMS = 4;
	// const int PRIORITY_TWO = 2;

	puts ("Program Start\n");


	pqueueCreate (&sThePQ);
	// pqueueCreate (NULL);
	// ERROR CHECKING
	success ("PQ Create");

	assert (pqueueSize (&sThePQ) == 0, "pqueueSize is 0",
																		 "pqueueSize is not 0");

	// pqueueSize(NULL);
	// ERROR CHECKING

	assert (pqueueIsEmpty (&sThePQ), "pqueueIsEmpty", "!pqueueIsEmpty");

	// pqueueIsEmpty(NULL);
	// ERROR CHECKING

	// priority 0-3
	for( i = 0; i < MAX_ITEMS; i++)
	{
		pqueueEnqueue (&sThePQ, &i, sizeof (int), i);
	}

	// pqueueEnqueue (NULL, &i, sizeof(int), i);
	// pqueueEnqueue (&sThePQ, NULL, sizeof(int), i);
	// pqueueEnqueue (&sThePQ, &i, sizeof(0), i);
	// pqueueEnqueue (NULL, NULL, sizeof(0), i);
	// ERROR CHECKING

	assert (MAX_ITEMS == pqueueSize (&sThePQ), "pqueueSize is correct",
																		 "pqueueSize is not correct");


	// priority 0-3
	for( i = 0; i < MAX_ITEMS; ++i)
	{
		pqueueDequeue (&sThePQ, &dataValue, sizeof (int), &priorityValue);

		if( dataValue != i || priorityValue != i)
		{
			assert(dataValue == i && priorityValue == i, "",
					"Priority 0-3 error");
			printf("Priority: %d != %d \n", priorityValue, i);
		}
	}

	// pqueueDequeue (NULL, &i, sizeof(int), &i);
	// pqueueDequeue (&sThePQ, NULL, sizeof(int), &i);
	// pqueueDequeue (&sThePQ, &i, sizeof(0), &i);
	// pqueueDequeue (&sThePQ, &i, sizeof(int), NULL);
	// pqueueDequeue (NULL, NULL, sizeof(0), i);
	// ERROR CHECKING

	assert (pqueueSize (&sThePQ) == 0, "pqueueSize is 0",
																		 "pqueueSize is not 0");

	pqueueTerminate(&sThePQ);

	// pqueueTerminate(NULL);
	// ERROR CHECKING

	success ("PQ Terminate");


	puts ("\nProgram End");

	return EXIT_SUCCESS;
}
