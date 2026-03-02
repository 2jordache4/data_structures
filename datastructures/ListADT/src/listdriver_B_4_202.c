/**************************************************************************
 File name:   listdriver_B_4_202.c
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
  lstInsertAfter (&sTheList, &intValue, sizeof (int));

  intValue = TEST_VALUE + 2;
  lstInsertAfter (&sTheList, &intValue, sizeof (int));

  lstFirst (&sTheList);
  lstNext (&sTheList);

  intValue = TEST_VALUE + 1;
  lstInsertBefore (&sTheList, &intValue, sizeof (int));

  lstFirst (&sTheList);
  for (int i = 0; i < 3 ; ++i) { 
    intValue = 0;
    lstPeek (&sTheList, &intValue, sizeof (int));
    assert (TEST_VALUE + i == intValue, "correct value", 
      "incorrect value");
    lstNext (&sTheList);
  }

  lstTerminate (&sTheList);

  puts ("Driver End");
  return EXIT_SUCCESS;
}