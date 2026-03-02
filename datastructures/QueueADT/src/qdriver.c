/****************************************************************************
 File name:  	qdriverpublic.c
 Author:     	jordan cousineau
 Date:       	november 10, 2022
 Class:			CS 300
 Assignment:	Queue
 Purpose:		Basic Q functionality
 ****************************************************************************/

#include "../include/queue.h"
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

 Description: test all the functionality of the queue

 Parameters:	none
 Returned:	 	none
 ****************************************************************************/
 
 int main (){
    Queue sTheQ;
	int dataValue;
	int i;
	int bigNumber = 10000, size = 0;
	const int MAX_ITEMS = 4;

	puts ("\nProgram Start\n");

	queueCreate (&sTheQ);
	success ("Q Create");

	assert (queueSize (&sTheQ) == 0, "queueSize is 0",
									 "queueSize is not 0");


	// pqueueSize(NULL);
	// ERROR CHECKING

	assert (queueIsEmpty (&sTheQ), "queueIsEmpty", "!queueIsEmpty");

	// pqueueIsEmpty(NULL);
	// ERROR CHECKING
	
	// queueEnqueue (NULL, &i, sizeof(int));
	// queueEnqueue (&sThePQ, NULL, sizeof(int));
	// queueEnqueue (NULL, NULL, sizeof(0));
	// ERROR CHECKING

	// queueDequeue (NULL, &i, sizeof(int), &i);
	// queueDequeue (&sThePQ, NULL, sizeof(int));
	// queueDequeue (NULL, NULL, sizeof(0));
	// ERROR CHECKING


	for( i = 0; i < MAX_ITEMS; ++i)
	{
		queueEnqueue (&sTheQ, &i, sizeof (int));
	}

	assert (MAX_ITEMS == queueSize (&sTheQ), "queueSize is correct",
										     "queueSize is not correct");
	
	queuePeek(&sTheQ, &dataValue, sizeof(int));

	assert(0 == dataValue,
			"Peek found (3,0)", "Peek did not find (3,0)");

	for( i = 0; i < MAX_ITEMS; ++i)
	{
		queueDequeue (&sTheQ, &dataValue, sizeof (int));
	}

	assert (queueSize (&sTheQ) == 0, "queueSize is 0",
									 "queueSize is not 0");

	assert (queueIsEmpty(&sTheQ), "Queue is empty", "Queue is not empty");

	queueTerminate(&sTheQ);
	dataValue = 0;

	success ("Q Terminate");

	for (int i = 0; i <= 2; i++) {
		queueCreate (&sTheQ);
		success ("Q Create");
		queueTerminate(&sTheQ);
		success ("Q Terminate");

	}

	for (int i = 0; i < bigNumber; i++ )
	{
		if (!(i == queueSize (&sTheQ)))
		{
			printf ("%d is Error", i);
			failure ("Size is incorrect at Error");
		}
		queueEnqueue (&sTheQ, &i, sizeof (int));
	}
		assert ( bigNumber == queueSize (&sTheQ), "queueSize is correct",
													"queueSize is not correct");

		size = bigNumber;
	for (int i = 0; i < bigNumber; i++ )
	{
		queueDequeue (&sTheQ, &dataValue, sizeof (int));
		size--;
		if (!((size == queueSize (&sTheQ))))
		{
			printf ("%d is Error", i);
			failure ("Size is incorrect at Error");
		}
		if (!((i == dataValue)))
		{
			printf ("%d is Error", i);
			failure ("Queue peek incorrect at Error");
		}
	}
	assert ( size == queueSize (&sTheQ), "queueSize is correct",
										     "queueSize is not correct");

	puts ("\nProgram End\n");

	return EXIT_SUCCESS;
 }