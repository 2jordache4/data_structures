/**************************************************************************
 File name:   listdriver_B_1_202.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test lstLast
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test lstLast

 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
	const int TEST_VALUE = 300;
  List sTheList;
  int intValue;
  
	puts ("Driver Start");

	lstCreate (&sTheList);
	success ("List Created");

  intValue = TEST_VALUE;
  lstInsertAfter (&sTheList, &intValue, sizeof(int));
  lstLast (&sTheList);

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof(int));
  assert (TEST_VALUE == intValue, "last succeeds", "last fails");

  intValue = TEST_VALUE + 1;
  lstInsertAfter (&sTheList, &intValue, sizeof(int));
  lstFirst (&sTheList);

  lstLast (&sTheList);

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof(int));
  assert (TEST_VALUE + 1 == intValue, "last succeeds", "last fails");

  lstTerminate (&sTheList);

  puts ("Driver End");
  
  return EXIT_SUCCESS;
}