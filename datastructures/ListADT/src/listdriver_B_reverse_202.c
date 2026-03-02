/**************************************************************************
 File name:   listdriver_B_2_202.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test lstReverse
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test lstReverse
 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
  const int MAX = 1024;
	const int TEST_VALUE = 300;
  List sTheList;
  int intValue;
  char errorMsg[MAX];
  
	puts ("Driver Start");

	lstCreate (&sTheList);
	success ("List Created");

  for (int i = 0; i < 100; ++i) {
    intValue = TEST_VALUE + i;
    lstInsertAfter (&sTheList, &intValue, sizeof (int));

  }

  lstReverse (&sTheList);

  lstFirst (&sTheList);
  for (int i = 99; i >= 0; --i) {
    intValue = 0;
    lstPeek (&sTheList, &intValue, sizeof (int));

    if (TEST_VALUE + i != intValue ) {
      snprintf (errorMsg, MAX, "lstReverse Fails  (expected) %d != %d (actual)", 
        TEST_VALUE + i, intValue);
      assert (TEST_VALUE + 1 == intValue, "", errorMsg);
    }
    lstNext (&sTheList);
  }

  lstFirst (&sTheList);
  lstLast (&sTheList);

  intValue = 0;
  lstPeek (&sTheList, &intValue , sizeof (int));

  assert (TEST_VALUE == intValue, "lstReverse sets lstLast correctly", 
      "lstReverse does not set lstLast correctly");
  

  lstTerminate (&sTheList);

  puts ("Driver End");
  return EXIT_SUCCESS;
}