/**************************************************************************
 File name:   listdriver_B_2_202.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test lstDeleteCurrent
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test lstDeleteCurrent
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
  lstInsertAfter (&sTheList, &intValue, sizeof (int));
  lstFirst (&sTheList);

  intValue = 0;
  lstDeleteCurrent (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE == intValue, "delete current returns correct data succeeds", 
  "delete current returns incorrect data");

  assert (0 == lstSize (&sTheList) , "Size correct after delete current",
   "Size incorrect after delete current");
  
  assert(true == lstIsEmpty (&sTheList) , "IsEmpty correct after delete current",
   "IsEmpty incorrect after delete current");
  
  lstTerminate (&sTheList);

  lstCreate (&sTheList);
  for (int i = 0; i < 3 ; ++i) { 
    intValue = TEST_VALUE + i;
    lstInsertAfter (&sTheList, &intValue, sizeof (int));
  }

  lstFirst (&sTheList);
  lstNext (&sTheList);

  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE + 1 == intValue, "correct value", 
  "incorrect value");

  intValue = 0;
  lstDeleteCurrent (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE + 1 == intValue, "delete current returns correct value", 
  "delete current returns incorrect value");

  lstFirst (&sTheList);
  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE == intValue, "correct value", 
  "incorrect value");

  lstNext (&sTheList);

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE + 2 == intValue, "correct value", 
  "incorrect value");

  lstNext (&sTheList);

  assert (false == lstHasCurrent (&sTheList), "Delete worked", "Delete failed");

  lstTerminate (&sTheList);

  puts ("Driver End");
  return EXIT_SUCCESS;
}