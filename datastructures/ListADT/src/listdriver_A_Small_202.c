/**************************************************************************
 File name:  listdriver_A_Small.c
 Author:     Computer Science, Pacific University
 Date:
 Class:
 Assignment:
 Purpose:
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"

/**************************************************************************
 Function: 	 	success

 Description: print a success message

 Parameters:	szStr - the message to print
 Returned:	 	none
 *************************************************************************/
static void success (char * szStr)
{
	printf ("SUCCESS: %s\n", szStr);
}

/**************************************************************************
 Function: 	 	failure

 Description: print a failure message

 Parameters:	szStr - the message to print
 Returned:	 	none
 *************************************************************************/
static void failure (char * szStr)
{
	printf ("FAILURE: %s\n", szStr);
	exit (EXIT_FAILURE);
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
/**************************************************************************
 Function: 	 	printList

 Description: Prints a list of integers for debugging purposes.

 Parameters:	sTheList - the list of integers to be printed

 Returned:	 	none
 *************************************************************************/
static void printIntList (List sTheList)
{
	int i, theIntData;

	if (!lstIsEmpty (&sTheList))
	{
		printf ("         ");
		lstFirst (&sTheList);
		for (i = 0; i < lstSize (&sTheList); ++i)
		{
			lstPeek(&sTheList, &theIntData, sizeof(int));
			printf ("%d ", theIntData);

			lstNext (&sTheList);
		}
		printf ("\n");
	}
}
/**************************************************************************
 Function: 	 	main

 Description: test all the functionality of the list

 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
	List sTheList;
	int i, intValue;
	int numValues;
	int count;
	char *szData = "CS300";
	char charValue;

	puts ("Driver Start");

	srand (12);

	// run everything twice so you call
	// create after terminate!
	for (count = 0; count < 2 ; ++count)
	{
		lstCreate (&sTheList);
		success ("List Created");

		assert( 0 == lstSize (&sTheList), "The list size is 0",
				"The list size is not 0");


		assert( lstIsEmpty (&sTheList), "The list is empty",
				"The list is not empty");

		numValues = 10;
		for (i = 0; i < numValues; ++i)
		{
			lstInsertAfter (&sTheList, &i, sizeof (int));

			if( i+1 != lstSize (&sTheList) )
			{
				assert( i+1 == lstSize (&sTheList), "The list size correctly sized",
					"The list size is wrong");
			}
		}

		lstFirst (&sTheList);

		assert( lstHasCurrent(&sTheList), "The list has current", "Current is not found");
		
		for (i = 0; i < numValues; ++i)
		{
			lstPeek(&sTheList, &intValue, sizeof(int));
			if (i != intValue)
			{
				assert( i == intValue, "Peek returns the correct value (int)",
						"Peek return the incorrect value (int)");
			}
			lstNext (&sTheList);
		}

		assert( ! lstIsEmpty (&sTheList), "The list is NOT empty",
				"The list is empty");

		assert( numValues == lstSize (&sTheList), "The list size is 10 ",
				"The list size is not 10");

		// For debugging purposes only
		//printIntList (sTheList);

		lstTerminate (&sTheList);
		success ("List Terminated");

	}

	// use char data.
	lstCreate (&sTheList);
	success ("List Created");

	numValues = strlen(szData);
	for (i = 0; i < numValues; ++i)
	{
		lstInsertAfter (&sTheList, &(szData[i]), sizeof (char));
	}

	lstFirst (&sTheList);

	for (i = 0; i < numValues; ++i)
	{
		lstPeek(&sTheList, &charValue, sizeof(char));
		if (szData[i] != charValue)
		{
			assert( szData[i] == charValue, "Peek returns the correct value (char)",
					"Peek return the incorrect value (char)");
		}
		lstNext (&sTheList);
	}

	lstTerminate(&sTheList);
	lstCreate(&sTheList);

	assert( 0 == lstSize (&sTheList), "The list size is 0",
			"The list size is not 0");


	assert( lstIsEmpty (&sTheList), "The list is empty",
			"The list is not empty");

	charValue = 'A';
	lstInsertAfter(&sTheList, &charValue, sizeof(char));

	charValue = 'B';
	lstInsertAfter(&sTheList, &charValue, sizeof(char));

	lstFirst(&sTheList);

	assert('A' == *(char*)lstPeek(&sTheList, &charValue, sizeof(char)), 
		"lstFirst moves correctly", "lstFirst not moving correctly");

	lstNext(&sTheList);
	lstFirst(&sTheList);

	assert('A' == *(char*)lstPeek(&sTheList, &charValue, sizeof(char)), 
		"lstFirst moves correctly", "lstFirst not moving correctly");


	lstTerminate(&sTheList);

	lstCreate(&sTheList);

	// insert head
	charValue = 'C';
	lstInsertAfter(&sTheList, &charValue, sizeof(char));
	
	// insert tail
	charValue = '!';
	lstInsertAfter(&sTheList, &charValue, sizeof(char));

	// insert middle
	lstFirst(&sTheList);
	charValue = 'S';
	lstInsertAfter(&sTheList, &charValue, sizeof(char));

	lstFirst(&sTheList);

	lstPeek(&sTheList, &charValue, sizeof(char));
	assert('C' == charValue, "insert head worked", "insert head failed");

	lstNext(&sTheList);
	lstPeek(&sTheList, &charValue, sizeof(char));
	assert('S' == charValue, "insert middle worked", "insert middle failed");
	
	lstNext(&sTheList);
	lstPeek(&sTheList, &charValue, sizeof(char));
	assert('!' == charValue, "insert tail worked", "insert tail failed");
	
	lstFirst(&sTheList);

	char msg[] = {'C', 'S', '!'};
	i =0;
	while( lstHasCurrent(&sTheList))
	{
		lstPeek(&sTheList, &charValue, sizeof(char));
		assert(msg[i] == charValue, "lstHasCurrent is ok", "lstHasCurrent failed");
		i++;
		lstNext(&sTheList);
	}
	lstTerminate(&sTheList);

	puts ("Driver End");
	return EXIT_SUCCESS;
}
