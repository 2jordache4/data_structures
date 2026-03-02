/**************************************************************************
 File name:		  ht.h
 Author:        CS, Pacific University
 Date:          12.5.2022
 Class:         CS300
 Assignment:    HashTable Interface
 Purpose:       This file defines the constants, data structures, and
                function prototypes for implementing a hashtable data structure.
 *************************************************************************/

#ifndef HT_H_
#define HT_H_

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "../../ListADT/include/list.h"

//*************************************************************************
// User-defined types
//*************************************************************************
typedef uint32_t (*htFunc) (void*);
typedef int (*htCompare) (void*, void*);
typedef void (*htPrnt) (void*, void*);

typedef struct HashTableElement *HashTableElementPtr;
typedef struct HashTableElement
{
  void* pKey;
  void* pData;
} HashTableElement;

typedef struct HashTable *HashTablePtr;
typedef struct HashTable
{
  int htSize;
  ListPtr psList;
  htFunc phtFunc;
  htCompare phtComp;
  htPrnt phtPrint;
} HashTable;

//*************************************************************************
//										Allocation and Deallocation
//*************************************************************************
extern void htCreate (HashTablePtr psHT, int size, htFunc pHTFunc, 
                      htCompare pHTcomp, htPrnt pHTprint);
// results: If HT can be created, then HQ exists and is empty

extern void htTerminate (HashTablePtr psHT);
// results: Terminate the hashtable

//*************************************************************************
//									Insertion, Deletion, and Updating
//*************************************************************************
extern bool htInsert (HashTablePtr psHT, void *pKey, int keySize,
                      void *pData, int dataSize);
// results: create a hash for the key and put it in the hashtable

extern bool htDelete (HashTablePtr psHT, void *pKey, void *pData, int dataSize);
// results: will find and delete a key 

extern bool htUpdate (HashTablePtr psHT, void *pKey, int keySize,
                      void *pData, int dataSize);
// results: will have a key passed in and new data to update for the key

//*************************************************************************
//									      Status, and Printing
//*************************************************************************
extern bool htFind (HashTablePtr psHT, void *pKey, void *pData, int dataSize);
// results: will find the key and return the data through pData

extern bool htIsEmpty (const HashTablePtr psHT);
// results: If HT is empty, return true; otherwise, return false

extern void htPrint (HashTablePtr psHT);
// results: will print key and data for entire hashtable

#endif /* HT_H_ */