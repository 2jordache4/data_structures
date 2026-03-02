/**************************************************************************
 File name:   listdriver_3.c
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


/**************************************************************************
 Function: 	 	main

 Description: test create/insertAfter/hasCurrent/peek/size/empty/terminate

 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
	List sTheList;
	int tmpValue, counter;
	const int MAX_VALUES = 100000;
  const int MAX_STR = 1024;
  char msg[MAX_STR];

	puts ("Driver Start");

	lstCreate (&sTheList);
	success ("List Created");

  for (int i = 0; i < MAX_VALUES; i++) {
    lstInsertAfter (&sTheList, &i, sizeof(int));
  }

	assert (MAX_VALUES == lstSize (&sTheList), "The list size is correct",
			"The list size is not correct");

  lstFirst (&sTheList);
  for (int i = 0; i < MAX_VALUES; i++) {
    lstPeek (&sTheList, &tmpValue, sizeof(int));
    if ( i != tmpValue )
    {
      snprintf(msg, MAX_STR-1, 
        "For: Peek is not correct: i %d tmpValue %d", i, tmpValue);
    	assert (i == tmpValue , "For: Peek is correct",
		  	msg);
    }
    lstNext (&sTheList);
  }

  lstFirst (&sTheList);
  counter = 0;
  while (lstHasCurrent (&sTheList)) {
    lstPeek (&sTheList, &tmpValue, sizeof(int));
    if ( counter != tmpValue )
    {
      snprintf(msg, MAX_STR-1, 
        "While: Peek is not correct: counter %d tmpValue %d", counter, tmpValue);
    	assert (counter == tmpValue , "While: Peek is correct",
		  	msg);
    }
    counter++;
    lstNext (&sTheList);
  }

	lstTerminate (&sTheList);

	puts ("Driver End");
	return EXIT_SUCCESS;
}
