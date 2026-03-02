/**************************************************************************
 File name:   listdriver_B_5_202.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test lstUpdateCurrent
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test lstUpdateCurrent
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

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE == intValue, "correct value", 
      "incorrect value");


  intValue = TEST_VALUE + 2;
  lstUpdateCurrent (&sTheList, &intValue, sizeof (int));

  intValue = 0;
  lstPeek (&sTheList, &intValue, sizeof (int));
  assert (TEST_VALUE + 2 == intValue, "updateCurrent correct value", 
      "updateCurrent incorrect value");

  lstTerminate (&sTheList);

  puts ("Driver End");
  return EXIT_SUCCESS;
}