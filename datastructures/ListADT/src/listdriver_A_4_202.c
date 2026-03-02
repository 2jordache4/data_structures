/**************************************************************************
 File name:   listdriver_4.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test create/insertAfter and looping
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"

typedef struct BigData {
  int intValue;
  double doubleValue;
  char charValue;
} BigData;

/**************************************************************************
 Function: 	 	main

 Description: test create/insertAfter/hasCurrent/peek/size/empty/terminate

 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
	List sTheList;
	int counter;
	const int MAX_VALUES = 10000;
  const int MAX_STR = 1024;
  char msg[MAX_STR];
  BigData sData;

	puts ("Driver Start");

  for (int looper = 0; looper < 2 ; ++ looper) {
    lstCreate (&sTheList);
    success ("List Created");

    for (int i = 0; i < MAX_VALUES; i++) {

      sData.charValue = 'A' + (i % 26);
      sData.intValue = i;
      sData.doubleValue = i;

      lstInsertAfter (&sTheList, &sData, sizeof(BigData));
    }

    assert (MAX_VALUES == lstSize (&sTheList), "The list size is correct",
        "The list size is not correct");

    lstFirst (&sTheList);
    for (int i = 0; i < MAX_VALUES; i++) {
      lstPeek (&sTheList, &sData, sizeof(BigData));
      if ( i != sData.intValue || i != sData.doubleValue || 
      'A' + (i % 26) != sData.charValue)
      {
        snprintf(msg, MAX_STR-1, 
          "For: Peek is not correct: i %d", i);
        assert ( false, "For: Peek is correct",	msg);
      }
      lstNext (&sTheList);
    }

    lstFirst (&sTheList);
    counter = 0;
    while (lstHasCurrent (&sTheList)) {
      lstPeek (&sTheList, &sData, sizeof(BigData));
      if ( counter != sData.intValue || counter != sData.doubleValue || 
      'A' + (counter % 26) != sData.charValue)
      {
        snprintf(msg, MAX_STR-1, 
          "While: Peek is not correct: counter %d", counter);
        assert ( false, "While: Peek is correct",	msg);
      }
      lstNext (&sTheList);
      counter ++;
    }

    lstTerminate (&sTheList);
  }

	puts ("Driver End");
	return EXIT_SUCCESS;
}
