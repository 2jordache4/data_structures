/**************************************************************************
 File name:  invoice.c
 Author:     Jordan Cousineau
 Date:       12/05/2022
 Class:      CS300
 Assignment: Invoice
 Purpose:    Create a driver for invoice
 *************************************************************************/
#include "../../ListADT/include/list.h"
#include "../include/ht.h"
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>

#define MAX 30

typedef struct itemPtr *itemPtr;
typedef struct Item
{
  char itemName [MAX];
  char brand [MAX];
} Item; 



/****************************************************************************
 Function: 	 	hashInt

 Description: create a hashkey for the hash table

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static uint32_t hashInt (void *pData)
{
  if (NULL == pData)
  {
    reportError;
  }
  int key = *(int*) pData;
  uint32_t middle;
  key = key * key; 
  middle = (key & 0x000ff000) >> 12;

 return middle; // % HASHTABLESIZE
}

/****************************************************************************
 Function: 	 	hashChar

 Description: create a hashkey for the hash table

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static uint32_t hashChar(void *szData)
{
  if (NULL == szData)
  {
    reportError;
  }
  unsigned int value = 1;
  int length = strlen (szData);
  char *pData = szData;
  int i;

  for(i = 0 ; i < length; ++i)
  {
    value = pData[i] + 31 * value;
  }

  return value; // % HASHTABLESIZE
}

/****************************************************************************
 Function: 	 	compareChar

 Description: compare two char hashkeys

 Parameters:	pKey1 - passing in a key to compare
              pKey2 - passing in another key to compare

 Returned:	 	0 if pKey1 is larger, 1 otherwise. Two if they're equal
 ****************************************************************************/
static int compareChar (void *pKey1, void *pKey2)
{
  if (NULL == pKey1)
  {
    reportError;
  }
  if (NULL == pKey2)
  {
    reportError;
  }
  return strcmp (pKey1,pKey2);
}

/****************************************************************************
 Function: 	 	compareInt

 Description: compare two int hashkeys

 Parameters:	pKey1 - passing in a key to compare
              pKey2 - passing in another key to compare

 Returned:	 	<0 if pKey1 is larger, >0 otherwise. ==0 if they're equal
 ****************************************************************************/
static int compareInt (void *pKey1, void *pKey2)
{

  if (NULL == pKey1)
  {
    reportError;
  }
  if (NULL == pKey2)
  {
    reportError;
  }

  int compare;

  if ( *(int*) pKey1 == *(int*) pKey2)
  {
    compare = 0;
  }
  else if ( *(int*) pKey1 < *(int*) pKey2)
  {
    compare = -1;
  }
  else if ( *(int*) pKey1 > *(int*) pKey2)
  {
    compare = 1;
  }

  return compare;
}

/****************************************************************************
 Function: 	 	printItem

 Description: print the key and data for an item

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static void printItem (void *pKey, void *pData)
{
  if (NULL == pKey)
  {
    reportError;
  }
  if (NULL == pData)
  {
    reportError;
  }
  Item data = *(Item*) pData;
  printf ("%d %s, %s ", *(int*) pKey, data.itemName, data.brand );
}

/****************************************************************************
 Function: 	 	printCon

 Description: print the key and data for a conversion

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static void printCon (void *pKey, void *pData)
{
  if (NULL == pKey)
  {
    reportError;
  }
  if (NULL == pData)
  {
    reportError;
  }
  printf ("%s %lf ", (char*) pKey, *(double*) pData );
}

/****************************************************************************
 Function:    	loadConversions

 Description: 	Read a file and load conversions into a hash table

 Parameters:  	psHT - the hash to load
 
 Returned:    	None
 ****************************************************************************/
void loadConversions (HashTablePtr psHT)
{
  FILE *pLC;
  char key[MAX];
  memset (key, '\0', MAX);
  double value;


  pLC = fopen ("data/conversions.dat","r");
  fscanf (pLC, "%s %lf",key, &value);
	while (!feof(pLC))
	{
    htInsert (psHT, &key, sizeof(key), &value, sizeof(double));
		fscanf (pLC, "%s %lf",key, &value);
	}
	fclose (pLC);
}

/****************************************************************************
 Function:    	loadItems

 Description: 	Read a file and load items into a hash table

 Parameters:  	psHT - the hash to load
 
 Returned:    	None
 ****************************************************************************/
void loadItems (HashTablePtr psHT)
{
  FILE *pLI;
  Item lItem;
  memset (lItem.brand, '\0', MAX);
  memset (lItem.itemName, '\0', MAX);
  int numItem;

  pLI = fopen ("data/items.dat","r");
  fscanf (pLI, "%d %s %s",&numItem, lItem.itemName, lItem.brand);
	while (!feof(pLI))
	{
    htInsert (psHT, &numItem, sizeof(numItem), &lItem, sizeof(Item));
		memset (lItem.brand, '\0', MAX);
    memset (lItem.itemName, '\0', MAX); 
    fscanf (pLI, "%d %s %s",&numItem, lItem.itemName, lItem.brand);
	}
	fclose (pLI);
}

/****************************************************************************
 Function:    	loadActions

 Description: 	Read a file and load actions into a hash table

 Parameters:  	psHT - the hash to load
 
 Returned:    	None
 ****************************************************************************/
void loadActions (HashTablePtr psItemHT, HashTablePtr psCostHT)
{
  FILE *pLA, *pLAF;

  int item, quantity;
  double price, conversionRate, totalPrice;
  char conversion[MAX];
  Item data;

  pLA = fopen ("data/actions.dat","r");
  pLAF = fopen ("data/invoice.dat", "w");
  fscanf (pLA, "%d %d %lf %s",&item, &quantity, &price, conversion);
	while (!feof(pLA))
	{
    htFind (psItemHT, &item, &data, sizeof(Item));
    htFind (psCostHT, &conversion, &conversionRate, sizeof(double));
    price *= conversionRate;
    totalPrice = price * quantity;
    fprintf (pLAF, "%d %s, %s %d %0.2lf %0.2lf \n", item, data.itemName, 
            data.brand, quantity, price, totalPrice);
    fscanf (pLA, "%d %d %lf %s",&item, &quantity, &price, conversion);
	}
	fclose (pLA);
  fclose(pLAF);
}

/****************************************************************************
 Function: 	 	main

 Description: Create a driver to handle invoice

 Parameters:	none

 Returned:	 	none
 ****************************************************************************/
int main () 
{
  HashTable sTheConHT, sTheItemHT;
  htCreate (&sTheConHT, 1000, hashChar, compareInt, printCon);
  htCreate (&sTheItemHT, 256, hashInt, compareChar, printItem);
  loadConversions (&sTheConHT);
  loadItems (&sTheItemHT);
  loadActions (&sTheItemHT, &sTheConHT);
  htTerminate (&sTheConHT);
  htTerminate (&sTheItemHT);

  return EXIT_SUCCESS;
}