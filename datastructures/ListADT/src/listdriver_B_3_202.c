/**************************************************************************
 File name:   listdriver_B_3_202.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test lstInsertBefore
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test lstInsertBefore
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
  lstInsertBefore(&sTheList, &intValue, sizeof (int));

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE  == intValue, "First InsertBefore correct value", 
  "First InsertBefore incorrect value");

  intValue = TEST_VALUE + 1;
  lstInsertBefore(&sTheList, &intValue, sizeof (int));


  lstFirst (&sTheList);
  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE + 1 == intValue, "Second InsertBefore correct value", 
  "Second InsertBefore incorrect value");

  lstNext (&sTheList);

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE == intValue, "correct value", 
  "incorrect value");

  lstNext (&sTheList);

  assert (false == lstHasCurrent (&sTheList), "Walked off list",
   "Failed to walk off list");

  lstTerminate (&sTheList);

  puts ("Driver End");
  return EXIT_SUCCESS;
}