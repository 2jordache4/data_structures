/**************************************************************************
 File name:  htdriver.c
 Author:     Jordan Cousineau
 Date:       12/05/2022
 Class:      CS300
 Assignment: Hashtables
 Purpose:    Test the functions for a hashtable
 *************************************************************************/
#include "../../ListADT/include/list.h"
#include "../include/ht.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function: 	 	success

 Description: print a success message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void success (char * szStr)
{
	printf ("SUCCESS: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	failure

 Description: print a failure message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void failure (char * szStr)
{
	printf ("FAILURE: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	assert

 Description: if the expression is true, assert success; otherwise, assert
 	 	 	 	 	 	 	failure

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void assert (bool bExpression, char *pTrue, char *pFalse)
{
	if (bExpression)
	{
		success (pTrue);
	}
	else
	{
		failure (pFalse);
	}
}

/****************************************************************************
 Function: 	 	hash

 Description: create a hashkey for the hash table

 Parameters:	pData - pointer to the hash data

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
static uint32_t hashChar (void *szData)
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

  if (*(int*) pKey1 == *(int*) pKey2)
  {
    compare = 0;
  }
  else if (*(int*) pKey1<*(int*) pKey2)
  {
    compare = -1;
  }
  else if (*(int*) pKey1>*(int*) pKey2)
  {
    compare = 1;
  }

  return compare;
}

/****************************************************************************
 Function: 	 	printInt

 Description: print the key and data

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static void printInt (void *pKey, void *pData)
{

  if (NULL == pKey)
  {
    reportError;
  }
  if (NULL == pData)
  {
    reportError;
  }
  printf ("%d %d \n", *(int*) pKey, *(int*) pData );
}

/****************************************************************************
 Function: 	 	printChar

 Description: print the key and data

 Parameters:	szData - pointer to the hash data

 Returned:	 	none
 ****************************************************************************/
static void printChar (void *pKey, void *pData)
{
  if (NULL == pKey)
  {
    reportError;
  }
  if (NULL == pData)
  {
    reportError;
  }
  printf ("%s %s \n", (char*) pKey, (char*) pData );
}

/****************************************************************************
 Function: 	 	htSize

 Description: return the size (for testing purposes)

 Parameters:	psHT  - hashtable pointer

 Returned:	 	size of hash array
 ****************************************************************************/
static int htSize (HashTablePtr psHT)
{
  if (NULL == psHT)
  {
    reportError;
  }
  return psHT->htSize;
}

/****************************************************************************
 Function: 	 	main

 Description: test all the functionality of the list

 Parameters:	none

 Returned:	 	none
 ****************************************************************************/
int main () 
{
  HashTable sTheIntHT, sTheCharHT;
  int testSize = 20;
  int difVal = 1, 
      i = 0, 
      j = 0;
  int outOrder1 = 5, 
      outOrder2 = 15, 
      outOrder3 = 10, 
      outOrder4 = 0,
      outOrderLoop = 2;
  const int THIRTY = 30,
            BIG_DATA = 1000;
  char charTest[30];
  char charTestData[30];
  char charBIG_DATA_key [BIG_DATA];
  char charBIG_DATA_data [BIG_DATA];
  char charBIG_DATA_FOUND [BIG_DATA];
  char letter[2];
  bool bInsert = true, bUpdate = true, bDelete = true;


  /*****************************************************************************
  ************************* HashTable Int Segment ******************************
  *****************************************************************************/

  puts ("\nProgram Start - Hashtable Int\n");

  for (i = 0; i < outOrderLoop; i++)
  {
    htCreate (&sTheIntHT, testSize, hashInt, compareInt, printInt);
    success ("HT Create");

    htTerminate (&sTheIntHT);
    success ("HT Terminate");
  }

  htCreate (&sTheIntHT, testSize, hashInt, compareInt, printInt);
  success ("HT Create");

  assert (htSize (&sTheIntHT) == testSize, "Hashtable size is correct",
                                           "Hashtable size is NOT correct");

  assert (htIsEmpty (&sTheIntHT), "Hashtable is empty",
                                  "Hashtable is NOT empty");

  for (i = 0; i < testSize; i++)
  {
    if (!htInsert (&sTheIntHT, &i, sizeof (i), &i, sizeof (i)) || 
        !(htFind (&sTheIntHT, &i, &i, sizeof (i))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 298");
      bInsert = false;
    }
  }

  assert (bInsert, "Hashtable inserted testSize amount of Elements (Sorted)",
          "Hashtable did not insert testSize amount of Elements (Sorted)");

  assert ( !(htIsEmpty (&sTheIntHT)), "Hashtable is  not empty",
                                      "Hashtable is empty");

  //htPrint(&sTheIntHT);

  for(i = 0; i < testSize; i++)
  {
    if(!(htUpdate (&sTheIntHT, &i, sizeof (i), &difVal, sizeof (difVal))) ||
       !(htFind (&sTheIntHT, &i, &difVal, sizeof (difVal))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 316");
      bUpdate = false;
    }
  }

  assert (htSize (&sTheIntHT) == testSize, "Hashtable size is correct",
                                      "Hashtable size is NOT correct");

  assert (bUpdate, "Hashtable updated testSize amount of Elements (Sorted)",
              "Hashtable did not update testSize amount of Elements (sorted)"); 

  //htPrint(&sTheIntHT);

  for (i = 0; i < testSize; i++)
  {
    if ( !(htDelete (&sTheIntHT, &i, &difVal, sizeof (difVal))))
    {
      failure ("DELETE DID NOT WORK ON LINE 332");
      bDelete = false;
    }
  }
  assert (bDelete, "Hashtable deleted testSize amount of Elements (Sorted)",
          "Hashtable did not delete testSize amount of Elements (Sorted)");

  htPrint (&sTheIntHT);

  assert (htIsEmpty (&sTheIntHT), "Hashtable is empty",
                                  "Hashtable is NOT empty");

  assert (htSize (&sTheIntHT) == testSize, "Hashtable size is correct",
                                           "Hashtable size is NOT correct");


  bInsert = true;
  bUpdate = true;
  bDelete = true;
  

  //**************************************************************************//
  //**********************  TEST OUT OF ORDER  *******************************//
  //**************************************************************************//
  for (i = 0; i < outOrderLoop; i++)
  {
    if ( !htInsert (&sTheIntHT, &outOrder1, sizeof (outOrder1), &outOrder4, 
        sizeof (outOrder4)) || 
        !(htFind (&sTheIntHT, &outOrder1, &difVal, sizeof (outOrder1))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 362");
      bInsert = false;
    }

    if (difVal != outOrder4)
    {
      failure ("htFind did not return the right Data");
    }

    if (!htInsert (&sTheIntHT, &outOrder2, sizeof (outOrder2), &outOrder1, 
        sizeof (outOrder1)) || 
        !(htFind (&sTheIntHT, &outOrder2, &difVal, sizeof (outOrder2))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 375");
      bInsert = false;
    }

    if (difVal != outOrder1)
    {
      failure ("htFind did not return the right Data");
    }

    if (!htInsert (&sTheIntHT, &outOrder3, sizeof (outOrder3), &outOrder2, 
        sizeof (outOrder2)) || 
        !(htFind (&sTheIntHT, &outOrder3, &difVal, sizeof(difVal))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 388");
      bInsert = false;
    }

    if (difVal != outOrder2)
    {
      failure ("htFind did not return the right Data");
    }

    if (!htInsert (&sTheIntHT, &outOrder4, sizeof (outOrder4), &outOrder3, 
        sizeof (outOrder3)) || 
        !(htFind (&sTheIntHT, &outOrder4, &difVal, sizeof (outOrder4))))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 401");
      bInsert = false;
    }

    if (difVal != outOrder3)
    {
      failure ("htFind did not return the right Data");
    }

    assert(bInsert, "Hashtable inserted 4 Elements (Not Sorted)",
                    "Hashtable did not insert Elements (Not Sorted)");
    
    //htPrint(&sTheIntHT);

    if (i == outOrderLoop - 1)
    {
      if (!htUpdate (&sTheIntHT, &outOrder1, sizeof (outOrder1), &outOrder2, 
        sizeof (outOrder2)) || 
        !(htFind (&sTheIntHT, &outOrder1, &difVal, sizeof (outOrder1))))
      {
        printf("FAILURE: UPDATE DID NOT WORK ON LINE 421");
        bUpdate = false;
      }

      if (difVal != outOrder2)
      {
        failure("htFind did not return the right Data");
      }

      if (!htUpdate (&sTheIntHT, &outOrder2, sizeof(outOrder2), &outOrder3, 
        sizeof(outOrder3)) || 
        !(htFind (&sTheIntHT, &outOrder1, &difVal, sizeof(outOrder1))))
      {
        failure ("UPDATE DID NOT WORK ON LINE 434");
        bUpdate = false;
      }

      if (difVal != outOrder2)
      {
        failure ("htFind did not return the right Data");
      }

      if (!htUpdate (&sTheIntHT, &outOrder3, sizeof (outOrder1), &outOrder4, 
        sizeof (outOrder4)) || 
        !(htFind (&sTheIntHT, &outOrder3, &difVal, sizeof (outOrder3))))
      {
        failure ("UPDATE DID NOT WORK ON LINE 447");
        bUpdate = false;
      }

      if (difVal != outOrder4)
      {
        failure ("htFind did not return the right Data");
      }

      if (!htUpdate (&sTheIntHT, &outOrder4, sizeof (outOrder1), &outOrder1, 
        sizeof (outOrder1)) || 
        !(htFind (&sTheIntHT, &outOrder4, &difVal, sizeof (outOrder4))))
      {
        failure ("UPDATE DID NOT WORK ON LINE 460");
        bUpdate = false;
      }

      if (difVal != outOrder1)
      {
        failure ("htFind did not return the right Data");
      }

      assert (bUpdate, "Hashtable Updated 4 Elements (Not Sorted)",
                      "Hashtable did not Update Elements (Not Sorted)");
    }

    if (!(htDelete (&sTheIntHT, &outOrder1, &difVal, sizeof (difVal))))
    {
      failure ("DELETE DID NOT WORK ON LINE 477");
      bDelete = false;
      
    }
    if (i == outOrderLoop - 1)
    {
      if (difVal != outOrder2)
      {
        failure ("htFind did not return the right Data");
      }
    }
    else
    {
      if (difVal != outOrder4)
      {
        failure ("htFind did not return the right Data");
      }
    }

    if (!(htDelete (&sTheIntHT, &outOrder2, &difVal, sizeof (difVal))))
    {
      failure ("DELETE DID NOT WORK ON LINE 498");
      bDelete = false;
    }
    
    if (i == outOrderLoop - 1)
    {
      if (difVal != outOrder3)
      {
        failure ("htFind did not return the right Data");
      }
    }
    else
    {
      if (difVal != outOrder1)
      {
        failure ("htFind did not return the right Data");
      }
    }

    if (!(htDelete (&sTheIntHT, &outOrder3, &difVal, sizeof (difVal))))
    {
      failure ("DELETE DID NOT WORK ON LINE 519");
      bDelete = false;
    }
    
    if (i == outOrderLoop - 1)
    {
      if (difVal != outOrder4)
      {
        failure ("htFind did not return the right Data");
      }
    }
    else
    {
      if (difVal != outOrder2)
      {
        failure ("htFind did not return the right Data");
      }
    }

    if (!(htDelete (&sTheIntHT, &outOrder4, &difVal, sizeof (difVal))))
    {
      failure ("DELETE DID NOT WORK ON LINE 540");
      bDelete = false;
    }

    if (i == outOrderLoop - 1)
    {
      if (difVal != outOrder1)
      {
        failure ("htFind did not return the right Data");
      }
    }

    else
    {
      if (difVal != outOrder3)
      {
        failure ("htFind did not return the right Data");
      }
    }

    assert (bDelete, "Hashtable deleted 4 elements (Not Sorted)",
                    "Hashtable did not delete 4 elements (Not Sorted");

    assert (htIsEmpty (&sTheIntHT), "Hashtable is Empty",
                                  "Hashtable is NOT Empty");
  }

  htTerminate (&sTheIntHT);
  success ("HT Terminate");

  //**************************************************************************//
  //************************    BIG DATA INT   *******************************//
  //**************************************************************************//
  bInsert = true;
  bUpdate = true;
  bDelete = true;
  htCreate (&sTheIntHT, BIG_DATA, hashInt, compareInt, printInt);
  puts ("SUCCESS: HT Create");

  for (i = 0; i < BIG_DATA; i++)
  {
    j = i+1;
    if (!(htInsert (&sTheIntHT, &i, sizeof (i), &j, sizeof (j))) ||
       !(htFind (&sTheIntHT, &i, &difVal, sizeof (i))))
    {
      failure ("FAILURE: DID NOT INSERT OR FIND ON LINE 584");
      bInsert = false;
    }
    if (difVal != j)
    {
      failure ("Find did not return the correct data in insert BIG_DATA");
    }
  }
  assert (bInsert, "Hashtable inserted BIG_DATA Elements",
          "Hashtable did not insert BIG_DATA Elements");

  for (i = 0; i < BIG_DATA/2; i++)
  {
    j = i+1;
    if(!(htDelete (&sTheIntHT, &i, &difVal, sizeof (i))))
    {
      failure ("DELETE DID NOT WORK ON LINE 601");

      bDelete = false;
    }
    if (difVal != j)
    {
      failure ("Find did not return the correct data in delete BIG_DATA");
    }
  }

  assert (bInsert, "Hashtable deleted BIG_DATA/2 Elements",
                  "Hashtable did not delete BIG_DATA/2 Elements");

  for (i = 0; i < BIG_DATA/2; i++)
  {
    j = i+1;
    if(!(htInsert (&sTheIntHT, &i, sizeof (i), &j, sizeof (j))) ||
       !(htFind (&sTheIntHT, &i, &difVal, sizeof (i))))
    {
      failure ("FIND OR DELETE DID NOT WORK ON LINE 619");
      bInsert = false;
    }
    if (difVal != j)
    {
      failure ("Find did not return the correct data in insert BIG_DATA");
    }
  }
  assert (bInsert, "Hashtable inserted BIG_DATA/2 Elements",
         "Hashtable did not insert BIG_DATA/2 Elements");

  for (i = 0; i < BIG_DATA; i++)
  {
    j = i+1;
    if (!(htDelete (&sTheIntHT, &i, &difVal, sizeof (i))))
    {
      failure ("DELETE DID NOT WORK ON LINE 636");
      bDelete = false;
    }
    if (difVal != j)
    {
      failure ("Find did not return the correct data in delete BIG_DATA");
    }
  }

  assert (bInsert, "Hashtable deleted BIG_DATA Elements",
                  "Hashtable did not delete BIG_DATA Elements");

  assert (htIsEmpty (&sTheIntHT), "Hashtable is Empty",
                                "Hashtable is NOT Empty");

  htTerminate (&sTheIntHT);
  success ("HT Terminate");

  puts ("\nProgram End - Hashtable Int\n");

  /*****************************************************************************
  ************************* HashTable Char Segment *****************************
  *****************************************************************************/
  
  letter[0] = 'A';
  letter[1] = '\0';
  memset (charTest, '\0', THIRTY);
  memset (charTestData, '\0', THIRTY);
  bInsert = true;
  bUpdate = true;
  bDelete = true;

  puts ("Program Start - Hashtable Char\n");

  htCreate (&sTheCharHT, testSize, hashChar, compareChar, printChar);
  success ("HT Create");

  assert (htIsEmpty (&sTheCharHT), "Hashtable is empty",
                                   "Hashtable is NOT empty");

  for (i = 0; i < THIRTY-1; i++)
  { 
    letter[0] = 'A'+i;
    strncat (charTestData, letter, THIRTY-i);
    strncat (charTest, letter, THIRTY-i);
    if (htInsert (&sTheCharHT, &charTest, sizeof (charTest), &charTestData, 
                    sizeof (charTestData)) && 
                 !(htFind (&sTheCharHT, &charTest, &charTestData, THIRTY)))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 683");
      bInsert = false;
    }
  }
  assert (bInsert, "Hashtable inserted 29 elements (Not Sorted)",
                   "Hashtable did NOT insert 29 elements (Not Sorted)");

  assert (!(htIsEmpty (&sTheCharHT)), "Hashtable is  not empty",
                                "Hashtable is empty");

  // htPrint(&sTheCharHT);

  memset (charTest, '\0', THIRTY);
  memset (charTestData, '\0', THIRTY);

  for (i = 0; i < THIRTY-1; i++)
  {
    letter[0] = 'A'+i;
    strncat (charTestData, letter, THIRTY-i);
    strncat (charTest, letter, THIRTY-i);
    if (!(htDelete (&sTheCharHT, &charTest, &charTestData, THIRTY)))
    {
      failure ("DELETE DID NOT WORK ON LINE 707");
      bDelete = false;
    }
  }

  assert (bDelete, "Hashtable deleted 29 elements (Not Sorted)",
                  "Hashtable did NOT delete 29 elements (Not Sorted)");

  assert (htIsEmpty (&sTheCharHT), "Hashtable is empty",
                             "Hashtable is NOT empty");
  
  //htPrint(&sTheCharHT);

  htTerminate (&sTheCharHT);
  success ("HT Terminate");

  /*****************************************************************************
  ************************* HashTable Char BIG_DATA ****************************
  *****************************************************************************/
  htCreate (&sTheCharHT, BIG_DATA, hashChar, compareChar, printChar);
  success ("HT Create");

  bInsert = true;
  bDelete = true;
  memset (charBIG_DATA_key, '\0', BIG_DATA);
  memset (charBIG_DATA_data, '\0', BIG_DATA);
  memset (charBIG_DATA_FOUND, '\0', BIG_DATA);

  for (i = 1; i < BIG_DATA; i++){
    if (i%127 == 0)
    {
      i++;
    }
    letter[0] = ('\0' + i) % 127;
    strncat (charBIG_DATA_key, letter, BIG_DATA-i);
    strncat (charBIG_DATA_data, letter, BIG_DATA-i);
    if (htInsert (&sTheCharHT, &charBIG_DATA_key, sizeof (charBIG_DATA_key), 
                 &charBIG_DATA_data, sizeof (charBIG_DATA_data)) && 
                 !(htFind (&sTheCharHT, &charBIG_DATA_key, 
                   &charBIG_DATA_FOUND, BIG_DATA)))
    {
      failure ("INSERT OR FIND DID NOT WORK ON LINE 745");
      bInsert = false;
    }
    if (strcmp (charBIG_DATA_FOUND, charBIG_DATA_data) != 0)
    {
      failure ("Data found is not correct INSERT");
    }
  }

  assert (bInsert, "Hashtable inserted BIG_DATA Elements",
                   "Hashtable did NOT insert BIG_DATA Elements");

  memset (charBIG_DATA_key, '\0', BIG_DATA);
  memset (charBIG_DATA_data, '\0', BIG_DATA);
  memset (charBIG_DATA_FOUND, '\0', BIG_DATA);

  for (i = 1; i < BIG_DATA; i++){
    if (i%127 == 0)
    {
      i++;
    }
    letter[0] = ('\0' + i) % 127;
    strncat (charBIG_DATA_key, letter, BIG_DATA-i);
    strncat (charBIG_DATA_data, letter, BIG_DATA-i);
    if (!(htDelete (&sTheCharHT, &charBIG_DATA_key, 
                 &charBIG_DATA_FOUND, sizeof (charBIG_DATA_data))))
    {
      failure ("DELETE DID NOT WORK ON LINE 763");
      bDelete = false;
    }
    if (strcmp (charBIG_DATA_FOUND, charBIG_DATA_data) != 0)
    {
      failure ("Data found is not correct DELETE");
    }
  }

  assert (bDelete, "Hashtable deleted BIG_DATA elements",
                   "Hashtable did NOT delete BIG_DATA elements");

  assert (htIsEmpty (&sTheCharHT), "Hashtable is empty",
                                   "Hashtable is NOT empty");

  htTerminate (&sTheCharHT);
  success ("HT Terminate");

  puts ("\nProgram End - Hashtable Char\n");
  
  return EXIT_SUCCESS;
}