/**************************************************************************
 File name:   listdriver_2.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test create/insertAfter/hasCurrent/peek/size/empty/terminate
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
	int tmpValue, intValue = 300;
	
	puts ("Driver Start");

	lstCreate (&sTheList);
	success ("List Created");

  lstInsertAfter (&sTheList, &intValue, sizeof(int));

	assert (1 == lstSize (&sTheList), "The list size is 1",
			"The list size is not 1");


	assert (!lstIsEmpty (&sTheList), "The list is not empty",
  		"The list is empty");

	assert (lstHasCurrent (&sTheList), "The list has current",
  		"The list does not have current");

  lstPeek (&sTheList, &tmpValue, sizeof(int));
  assert (tmpValue == intValue, "Peek is correct", "Peek fails");

	lstTerminate (&sTheList);

	puts ("Driver End");
	return EXIT_SUCCESS;
}
