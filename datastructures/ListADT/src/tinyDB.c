/**************************************************************************
 File name:  tinyDB.c
 Author:     Jordan Cousineau
 Date:       10/6/2022
 Class:      CS300
 Assignment: LIST PART B
 Purpose:    Write the functions out for TinyDB
 *************************************************************************/

#include "../include/list.h"
#include <stdio.h>
#include <stdlib.h>
#define NOT_FOUND "ITEM NOT FOUND"

typedef struct Part
{
  unsigned int partNumber;
  double price;
} Part;

/****************************************************************************
 Function:    	find

 Description: 	Find a part in the database

 Parameters:  	psTheList - the list to search
                partNumber - the part number to search for
                psItem - return the found part
 
 Returned:    	true if the part is found, false otherwise
 ****************************************************************************/
bool find(ListPtr psTheList, int partNumber, Part *psItem)
{
  bool bFound = false;
  lstFirst(psTheList);
  for(int i = 0; i < lstSize(psTheList) && !bFound; i++){
    if ((((Part*) lstPeek(psTheList, psItem, 
           sizeof(Part)))->partNumber == partNumber)){
      bFound = true;
    }
    else{
     lstNext(psTheList);
    }
  }

  return bFound;
}

/****************************************************************************
 Function:    	printPart

 Description: 	Print a part to the screen

 Parameters:  	psItem - the part to print
 
 Returned:    	None
 ****************************************************************************/
void printPart(const Part *psItem)
{
  printf("Part Number: %d\tPrice: $%.2f\n", psItem->partNumber, psItem->price);
}

/****************************************************************************
 Function:    	print

 Description: 	Find and print a part to the screen, or print an error

 Parameters:  	psTheList - the list to search
                partNumber - the part number to search for
 
 Returned:    	None
 ****************************************************************************/
void print(ListPtr psTheList, int partNumber)
{
  Part psItem;
  if(find(psTheList, partNumber, &psItem)){
    printPart(&psItem);
  }
  else{
    printf("PRINT: %s Part Number: %d\n", NOT_FOUND, partNumber);
  }
}

/****************************************************************************
 Function:    	buy

 Description: 	Find a part and determine the cost of buying
                a quantity. Print a message the the screen

 Parameters:  	psTheList - the list to search
                partNumber - the part number to search for
                quantity - the quantity to buy
 
 Returned:    	None
 ****************************************************************************/
void buy(ListPtr psTheList, int partNumber, int quantity)
{
  Part psItem;
  printf ("BUY: ");
  if (find(psTheList, partNumber, &psItem)){
  print (psTheList,partNumber);
  printf("Quantity: %d Total Price : $%.2f \n", quantity,
        (quantity*psItem.price));
  }
  else{
    printf("%s Part Number: %d\n", NOT_FOUND, partNumber);
  }
}

/****************************************************************************
 Function:    	listAll

 Description: 	Print all the parts on the screen

 Parameters:  	psTheList - the list to print
 
 Returned:    	None
 ****************************************************************************/
void listAll(ListPtr psTheList)
{
  Part psItem;
  printf("Print All: \n ---------- \n");
  lstFirst (psTheList);

  for(int i = 0; i < lstSize(psTheList); i++){
    lstPeek(psTheList, &psItem, sizeof(Part));
    printPart(&psItem);
    lstNext(psTheList);
  }
   printf("---------- \n");
}

/****************************************************************************
 Function:    	delete

 Description: 	Delete a part from the list

 Parameters:  	psTheList - the list to delete from
                partNumber - the part number to delete
 
 Returned:    	None
 ****************************************************************************/
void delete(ListPtr psTheList, int partNumber)
{
  Part psItem;
  lstFirst(psTheList);
  printf ("DELETE: ");
  if (find (psTheList, partNumber, &psItem)){
  print (psTheList,partNumber);
  lstDeleteCurrent (psTheList, &psItem, sizeof(Part));
  }
  else{
    printf("%s Part Number: %d\n", NOT_FOUND, partNumber);
  }
}

/****************************************************************************
 Function:    	loadDB

 Description: 	Read a file and load parts into the list

 Parameters:  	psTheList - the list to load
 
 Returned:    	None
 ****************************************************************************/
void loadDB(ListPtr psTheList)
{
  FILE *pDB;
  Part sItem;

  pDB = fopen("data/items.dat","r");
  fscanf(pDB, "%d %lf",&sItem.partNumber, &sItem.price);
	while(!feof(pDB))
	{
    lstInsertAfter(psTheList, &sItem, sizeof(Part));

		fscanf(pDB, "%d %lf",&sItem.partNumber, &sItem.price);

    
	}
	fclose(pDB);
}

/****************************************************************************
 Function:    	main

 Description: 	Load parts and process database actions

 Parameters:  	None
 
 Returned:    	EXIT_SUCCES
 ****************************************************************************/
int main()
{
  FILE *pActions;
  // Part sItem;
  List sTheDB;
  char action;
  int partNumber;
  int quantity;

  lstCreate(&sTheDB);
  loadDB(&sTheDB);
  pActions = fopen("data/actions.dat","r");
	while(!feof(pActions))
	{
		fscanf(pActions, "%c",&action);

    switch(action)
    {
      case 'P':
        fscanf(pActions, "%d", &partNumber);
        print(&sTheDB, partNumber);
        break;
      case 'B':
        fscanf(pActions, "%d %d", &partNumber, &quantity);
        buy(&sTheDB, partNumber, quantity);
        break;
      case 'L':
        listAll(&sTheDB);
        break;
      case 'D':
        fscanf(pActions, "%d", &partNumber);
        delete(&sTheDB, partNumber);
        break;
    }
  }
  fclose(pActions);

  return EXIT_SUCCESS;
}
