/**************************************************************************
 File name:  ht.c
 Author:     Jordan Cousineau
 Date:       12/05/2022
 Class:      CS300
 Assignment: Hashtables
 Purpose:    Create the functions for Hashtable
 *************************************************************************/
#include "../../ListADT/include/list.h"
#include "../include/ht.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function:    	htCreate

 Description:   Create a hashtable

 Parameters:  	psHT        -   a hashtable pointer
                arraySize   -   size to malloc the array for a hashtable
 
 Returned:    	None
 ****************************************************************************/
void htCreate (HashTablePtr psHT, int size, htFunc pHTFunc, 
                      htCompare pHTcomp, htPrnt pHTprint)
{
  if (NULL == psHT){
    reportError;
  }
  if (NULL == pHTFunc){
    reportError;
  }
  if (NULL == pHTcomp){
    reportError;
  }
  if (NULL == pHTprint){
    reportError;
  }

  psHT->phtFunc = pHTFunc;
  psHT->phtComp = pHTcomp;
  psHT->phtPrint = pHTprint;

  psHT->htSize = size;
  psHT->psList = malloc (sizeof (List)*size);

  for (int i = 0; i < size; i++)
  {
    lstCreate (psHT->psList + i);
  }
}

/****************************************************************************
 Function:    	htTerminate

 Description:   Terminate a hashtable

 Parameters:  	psHT        -   a hashtable pointer
 
 Returned:    	None
 ****************************************************************************/
void htTerminate (HashTablePtr psHT)
{
  if (NULL == psHT){
    reportError;
  }

  HashTableElement htElement;
  int size; 

  for (int i = 0; i < psHT->htSize; i++)
  {
    if (lstIsEmpty (&(psHT->psList[i])))
    {
      lstTerminate (&(psHT->psList[i]));
    }
    else
    {
      lstFirst (&(psHT->psList[i]));
      size = lstSize (&(psHT->psList[i]));
      for (int j = 0; j < size; j++)
      {
        lstDeleteCurrent (&(psHT->psList[i]), &htElement, 
                          sizeof (HashTableElement));
        // free (htElement.pKey);
        // free (htElement.pData);
      }
      lstTerminate (&(psHT->psList[i]));
    }
  }

  psHT->htSize = 0;

  free (psHT->psList);
}


/****************************************************************************
 Function:    	htInsert

 Description:   Insert a key and data into the hashtable

 Parameters:  	psHT      - a hashtable pointer
                pKey      - Passed in key to insert
                keySize   - Key size to use for malloc
                pData     - Passed in data to insert
                dataSize  - Data size used for malloc 

 Returned:    	True if element can be inserted, false otherwise
 ****************************************************************************/
bool htInsert (HashTablePtr psHT,  void *pKey, int keySize, 
                void *pData, int dataSize)
{
  if (NULL == psHT){
    reportError;
  }
  if (NULL == pKey){
    reportError;
  }
  if (NULL == pData){
    reportError;
  }

  HashTableElement htElement;
  HashTableElement htTemp;

  int hash = (psHT->phtFunc (pKey) % psHT->htSize);
  bool bInsert = false;
  int size = lstSize (&(psHT->psList[hash]));

  htElement.pKey = malloc ((keySize));
  htElement.pData = malloc ((dataSize));
  memcpy (htElement.pKey, pKey, keySize);
  memcpy (htElement.pData, pData, dataSize);

  if (lstIsEmpty (&(psHT->psList[hash])))
  {
    lstInsertBefore (&(psHT->psList[hash]), &htElement, 
                     sizeof (HashTableElement));
    bInsert = true;
  }
  else
  {
    lstFirst (&(psHT->psList[hash]));
    lstPeek (&(psHT->psList[hash]), &htTemp, sizeof (HashTableElement));
    if (psHT->phtComp (htElement.pKey, htTemp.pKey) < 0)
    {
      lstInsertBefore (&(psHT->psList[hash]), &htElement, 
                       sizeof (HashTableElement));
      bInsert = true;
    }
    else 
    {
      for (int i = 0; i < size - 1; i++)
      {
        lstNext (&(psHT->psList[hash]));
        lstPeek (&(psHT->psList[hash]), &htTemp, sizeof (HashTableElement));
        if (psHT->phtComp (htElement.pKey, htTemp.pKey) < 0)
        {
          lstInsertBefore (&(psHT->psList[hash]), &htElement, 
                           sizeof (HashTableElement));
          bInsert = true;
        }
      }
      if (!(bInsert) && !(psHT->phtComp (htElement.pKey, htTemp.pKey) == 0))
      {
        lstLast (&(psHT->psList[hash]));
        lstInsertAfter (&(psHT->psList[hash]), &htElement, 
                        sizeof (HashTableElement));
        bInsert = true;
      }
    }
  }
  
  return bInsert;
}

/****************************************************************************
 Function:    	htDelete

 Description:   Insert a key and data into the hashtable

 Parameters:  	psHT      - a hashtable pointer
                pKey      - Passed in key to insert
 
 Returned:    	True if element can be found and deleted, false otherwise
 ****************************************************************************/
bool htDelete (HashTablePtr psHT, void *pKey, void *pData, int dataSize)
{
  if (NULL == psHT){
    reportError;
  }
  if (NULL == pKey){
    reportError;
  }

  HashTableElement htElement;
  htElement.pData = malloc (dataSize);
  htElement.pKey = NULL;
  int hash = (psHT->phtFunc (pKey) % psHT->htSize);
  bool bDelete = false;

  if (htFind (psHT, pKey, htElement.pData, dataSize))
  {
    free (htElement.pData);
    lstDeleteCurrent (&(psHT->psList[hash]), &htElement, 
                      sizeof (HashTableElement));
    memcpy (pData, htElement.pData, dataSize);
    free (htElement.pData);
    free (htElement.pKey);
    bDelete = true;
  }
  else 
  {
    free (htElement.pData);
    free (htElement.pKey);
  }
  
  return bDelete;
}

/****************************************************************************
 Function:    	htUpdate

 Description:   Find a key and its associated data

 Parameters:  	psHT      - a hashtable pointer
                pKey      - Passed in key to insert
                pData     - Passed in data to insert
                dataSize  - Data size used for malloc
 
 Returned:    	True if the key is found, false otherwise
 ****************************************************************************/
bool htUpdate (HashTablePtr psHT, void *pKey, int keySize, void *pData, 
               int dataSize)
{
  if (NULL == psHT){
    reportError;
  }
  if (NULL == pKey){
    reportError;
  }
  if (NULL == pData){
    reportError;
  }
  
  HashTableElement htElement;
  int hash = (psHT->phtFunc (pKey) % psHT->htSize);
  bool bUpdate = false;
  void *pdata;

  pdata = malloc (dataSize);

  if (!lstIsEmpty (&(psHT->psList[hash])))
  {
    if (htFind (psHT, pKey, pdata, dataSize))
    {
      lstPeek (&(psHT->psList[hash]), &htElement, sizeof (HashTableElement));
      memcpy (htElement.pData, pData, dataSize);
      lstUpdateCurrent (&(psHT->psList[hash]), &htElement, 
                        sizeof (HashTableElement));
      bUpdate = true;
    }
  }
  free (pdata);
  return bUpdate;
}
/****************************************************************************
 Function:    	htFind

 Description:   Find a key and its associated data

 Parameters:  	psHT      - a hashtable pointer
                pKey      - Passed in key to insert
                pData     - Passed in data to insert
                dataSize  - Data size used for malloc
 
 Returned:    	True if the key is found, false otherwise
 ****************************************************************************/
bool htFind (HashTablePtr psHT, void *pKey, void *pData, int dataSize)
{
  if (NULL == psHT){
    reportError;
  }
  if (NULL == pKey){
    reportError;
  }
  if (NULL == pData){
    reportError;
  }

  HashTableElement htElement;
  int hash = (psHT->phtFunc (pKey) % psHT->htSize);
  bool bFound = false;

  if (!(lstIsEmpty (&(psHT->psList[hash]))))
  {
    lstFirst (&(psHT->psList[hash]));

    for (int i = 0; i < lstSize (&(psHT->psList[hash])) && !bFound; i++)
    {
      lstPeek (&(psHT->psList[hash]), &htElement, sizeof (HashTableElement));
      if (psHT->phtComp(pKey, htElement.pKey) == 0)
      {
        bFound = true; 
        memcpy (pData, htElement.pData, dataSize);
      }
      else 
      {
        lstNext (&(psHT->psList[hash]));
      }
    }
  }
  return bFound;
}

/****************************************************************************
 Function:    	htIsEmpty

 Description:   Return the emptiness of the array

 Parameters:  	psHT - a hashtable pointer
 
 Returned:    	True if is empty, false otherwise
 ****************************************************************************/
bool htIsEmpty (const HashTablePtr psHT)
{
  if (NULL == psHT){
    reportError;
  }

  bool bIsEmpty = true;

  for (int i = 0; i < psHT->htSize && bIsEmpty; i++)
  {
    if (!(lstIsEmpty (psHT->psList+i)))
    {
      bIsEmpty = false;
    }
  }
  return bIsEmpty;
}

/****************************************************************************
 Function:    	htPrint

 Description:   Prints the hashtable keys and their associated data

 Parameters:  	psHT - a hashtable pointer
 
 Returned:    	None
 ****************************************************************************/
void htPrint (HashTablePtr psHT)
{
  if (NULL == psHT){
    reportError;
  }

  HashTableElement htElement;

  for (int i = 0; i < psHT->htSize; i++)
  {
    if (!(lstIsEmpty (&(psHT->psList[i]))))
    {
      lstFirst (&(psHT->psList[i]));
      for (int j = 0; j < lstSize (&(psHT->psList[i])); j++)
      {
        lstPeek (&(psHT->psList[i]), &htElement, sizeof (HashTableElement));
        printf ("Bucket %d", i);
        psHT->phtPrint (htElement.pKey, htElement.pData);
        lstNext (&(psHT->psList[i])); 
      }
    }
  }
}