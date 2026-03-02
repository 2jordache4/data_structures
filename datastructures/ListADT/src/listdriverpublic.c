/**************************************************************************
 File name:  listdriverpublic.c
 Author:     Computer Science, Pacific University
 Date:			 9/30/2022
 Class:			 CS300
 Assignment: ListADT
 Purpose:		 Create a list for the Airport Project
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
 Function: 	 	printIntList

 Description: Prints a list of integers for debugging purposes.

 Parameters:	sTheList - the list of integers to be printed

 Returned:	 	none
 *************************************************************************/
static void printIntList (List sTheList)
{
  // TODO: write this
	int intValue;
	lstFirst (&sTheList);
	for(int i = 0; i < lstSize(&sTheList); i++){
		printf ("%d \n", 
						* ( (int*) (lstPeek (&sTheList, &intValue, sizeof(int)))));
		lstNext (&sTheList);
	}
	
}
/**************************************************************************
 Function: 	 	printCharList

 Description: Prints a list of chars for debugging purposes.

 Parameters:	sTheList - the list of chars to be printed

 Returned:	 	none
 *************************************************************************/
static void printCharList (List sTheList)
{
  // TODO: write this
	int intValue;
	lstFirst (&sTheList);
	for(int i = 0; i < lstSize(&sTheList); i++){
		printf ("%c \n", 
		* ( (char*) (lstPeek (&sTheList, &intValue, sizeof(char)))));
		lstNext (&sTheList);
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
	// char *szData = "CS300";
	// char charValue;

	puts ("Driver Start");

	srand (12);

	// run everything twice so you call
	// create after terminate!

	for (count = 0; count < 2 ; ++count)
	{
		// lstCreate (NULL);
		// ERROR CHECKING

		lstCreate (&sTheList);
		success ("List Created");
	
		assert (0 == lstSize (&sTheList), "The list size is 0",
				"The list size is not 0");

		assert (lstIsEmpty (&sTheList), "The list is empty",
				"The list is not empty");

		// lstInsertAfter (NULL, &i, 0);
		// lstInsertAfter (&sTheList, NULL, 0);
		// lstInsertAfter (NULL, NULL, 0);

		numValues = 10;
		for (i = 0; i < numValues; ++i)
		{
			lstInsertAfter (&sTheList, &i, sizeof (int));

			if (i+1 != lstSize (&sTheList) )
			{
				assert (i+1 == lstSize (&sTheList), "The list size correctly sized",
					"The list size is wrong");
			}
		}

		// lstFirst (NULL);
		// ERROR CHECKING

		lstFirst (&sTheList);

		for (i = 0; i < numValues; ++i)
		{
			lstPeek (&sTheList, &intValue, sizeof(int));
			if (i != intValue)
			{
				assert ( i == intValue, "Peek returns the correct value (int)",
						"Peek return the incorrect value (int)");
			}
			lstNext (&sTheList);
		}

		// lstIsEmpty (NULL);
		// ERROR CHECKING

		// lstSize(NULL);
		// ERROR CHECKING

		assert (!lstIsEmpty (&sTheList), "The list is NOT empty",
				"The list is empty");

		assert (numValues == lstSize (&sTheList), "The list size is 10 ",
				"The list size is not 10");

		// For debugging purposes only
		// printIntList (sTheList);
	

		lstTerminate (&sTheList);

		// lstTerminate (NULL);
		// ERROR CHECKING

		// lstCreate (&sTheList);
		// for(int full = 0; full < 10000000; full++){
		// 	lstInsertAfter (&sTheList, &full, sizeof (int));
		// 	lstPeek (&sTheList, &intValue, sizeof (int));
		//	lstHasCurrent(&sTheList);
		// }
		// lstTerminate (&sTheList);
		// ERROR CHECKING

		// lstCreate(&sTheList);
		// for(char letter = 'A'; letter <= 'Z'; letter++){
		// 	lstInsertAfter (&sTheList, &letter, sizeof (char));
		// 	lstPeek (&sTheList, &intValue, sizeof (char));
		// 	lstHasCurrent(&sTheList);
		// }
		// 	lstTerminate(&sTheList);
		// ERROR CHECKING

	}


  // Part B
  
  lstCreate(&sTheList);
  i = 7;
	
	lstInsertAfter (&sTheList, &i, sizeof (int));
  i = 8;
  lstInsertAfter (&sTheList, &i, sizeof (int));
  i = 9;
  lstUpdateCurrent (&sTheList, &i, sizeof (int));

	// lstUpdateCurrent (NULL, &i, sizeof(int));
	// lstUpdateCurrent (&sTheList, &i, sizeof (int));
	// lstUpdateCurrent (NULL, NULL, 0);
	// ERROR CHECKING

  i = 0;
  lstPeek(&sTheList, &i, sizeof(int));
 	assert( i == 9, "Current was updated",
				"Current was NOT updated");
  
	//printIntList(sTheList);
	//Check Delete

  lstDeleteCurrent (&sTheList, &i, sizeof (int));

  // printIntList(sTheList);
	// lstDeleteCurrent (NULL, &i, sizeof(int));
	// lstDeleteCurrent (&sTheList, &i, sizeof (int));
	// lstDeleteCurrent (NULL, NULL, 0);
	// ERROR CHECKING

  i = 0;
  lstPeek(&sTheList, &i, sizeof(int));
 	assert( i == 7, "Delete worked",
				"Delete might not have worked");

  lstTerminate (&sTheList);

	lstCreate(&sTheList);
  i = 7;
	lstInsertBefore (&sTheList, &i, sizeof (int));
	// lstDeleteCurrent (&sTheList, &i, sizeof (int));
	// Checking for only one
  i = 8;
  lstInsertBefore (&sTheList, &i, sizeof (int));
	// i = 9;
	// lstInsertBefore (&sTheList, &i, sizeof (int));
	// Checking for middle
  lstFirst(&sTheList);
  i = 0;

	// lstInsertBefore (NULL, &i, sizeof(int));
	// lstInsertBefore (&sTheList, &i, sizeof (int));
	// lstInsertBefore (NULL, NULL, 0);
	// ERROR CHECKING

  lstPeek(&sTheList, &i, sizeof(int));
 	assert( i == 8, "lstFirst is correct",
				"lstFirst is NOT correct");
  lstLast(&sTheList);
  i = 0;

  lstPeek(&sTheList, &i, sizeof(int));
 	assert( i == 7, "lstLast is correct",
				"lstLast is NOT correct");
  
	lstTerminate(&sTheList);

	puts ("Driver End");

	// lstCreate(&sTheList);

	// for ( i = 0; i < 5; i++)
	// {
	// 	lstInsertAfter (&sTheList, &i, sizeof (int));
	// }
	// printIntList(sTheList);
	// lstReverse(&sTheList);
	// printIntList(sTheList);
	// Attempt at reverse, could not solve
	
	
	return EXIT_SUCCESS;
}
