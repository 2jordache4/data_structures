/**************************************************************************
 File name:   listdriver_1.c
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  List
 Purpose:     Test create/size/empty/terminate
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../include/list.h"
#include "../include/driverUtil_202.h"


/**************************************************************************
 Function: 	 	main

 Description: test create/size/empty/terminate functionality of list

 Parameters:	none
 Returned:	 	none
 *************************************************************************/

int main ()
{
	List sTheList;
	
	puts ("Driver Start");

	lstCreate (&sTheList);
	success ("List Created");

	assert (0 == lstSize (&sTheList), "The list size is 0",
			"The list size is not 0");


	assert (lstIsEmpty (&sTheList), "The list is empty",
  		"The list is not empty");

	lstTerminate (&sTheList);

	puts ("Driver End");
	return EXIT_SUCCESS;
}
