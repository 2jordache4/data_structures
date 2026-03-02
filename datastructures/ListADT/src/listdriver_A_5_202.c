/**************************************************************************
 File name:   listdriver_5.c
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
	int charValue;
	char msg[] = {'C', 'S', '!'};
	int i = 0;

	puts ("Driver Start");

	lstCreate (&sTheList);
		
	// insert head
	charValue = msg[0];
	lstInsertAfter(&sTheList, &charValue, sizeof(char));
		
	// insert tail
	charValue = msg[2];
	lstInsertAfter(&sTheList, &charValue, sizeof(char));
		
	// insert middle
	lstFirst(&sTheList);
	charValue = msg[1];
	lstInsertAfter(&sTheList, &charValue, sizeof(char));
		
	// validate
  lstFirst(&sTheList);

	lstPeek(&sTheList, &charValue, sizeof(char));
	assert(msg[0] == charValue, "insert head worked", "insert head failed");

	lstNext(&sTheList);
	lstPeek(&sTheList, &charValue, sizeof(char));
	assert(msg[1] == charValue, "insert middle worked", "insert middle failed");
	
	lstNext(&sTheList);
	lstPeek(&sTheList, &charValue, sizeof(char));
	assert(msg[2] == charValue, "insert tail worked", "insert tail failed");
	
	lstFirst(&sTheList);

	i =0;
	while( lstHasCurrent(&sTheList))
	{
		lstPeek(&sTheList, &charValue, sizeof(char));
		assert(msg[i] == charValue, "lstHasCurrent is ok", "lstHasCurrent failed");
		i++;
		lstNext(&sTheList);
	}
	lstTerminate(&sTheList);
		
	puts ("Driver End");
	return EXIT_SUCCESS;
}
