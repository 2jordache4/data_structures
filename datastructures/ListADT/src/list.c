/**************************************************************************
 File name:		list.c
 Author:      Jordan Cousineau
 Date:        09/30/2022
 Class:       CS300
 Assignment:  ListADT
 Purpose:     Understand, Create, and Test ListADT functions
 *************************************************************************/

#include "../include/list.h"
#include <stdlib.h>
#include <stdio.h>

/****************************************************************************
 Function:    	processError

 Description: 	Print an error message to the screen and exit.
                DO NOT EDIT THIS FUNCTION
                DO NOT CALL DIRECTLY
                Invoke via reportError;

 Parameters:  	szFile - the filename that generated the error
                line - the line in the file that generated the error
 
 Returned:    	None
 ****************************************************************************/
void processError (const char* szFile, const int line)
{
  fprintf(stderr, "ERROR: %s: %d\n", szFile, line);
  fflush (NULL);
  exit (EXIT_FAILURE);
}

/****************************************************************************
 Function:    	lstCreate

 Description: 	Initialize the list to empty

 Parameters:  	psList - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
void lstCreate (ListPtr psList){
  if ( NULL == psList ){
    reportError;
  }
  psList->numElements = 0;
  psList->psFirst = NULL;
  psList->psCurrent = NULL;
  psList->psLast = NULL;
}

/****************************************************************************
 Function:    	lstTerminate

 Description: 	Sets the list to empty

 Parameters:  	psList - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
void lstTerminate (ListPtr psList){

  if ( NULL == psList ){
    reportError;
  }

  for(int i = 0; i < psList->numElements; i++){
    lstFirst (psList);
    psList->psCurrent = psList->psFirst;
    free (psList->psCurrent->pData);
    if (psList->psCurrent->psNext != NULL){
      psList->psFirst = psList->psCurrent->psNext;
    }
    free (psList->psCurrent);
  }

  lstCreate (psList);
}

/****************************************************************************
 Function:    	lstSize

 Description: 	Determine the amount of nodes in List

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	Size of the List
 ****************************************************************************/
int lstSize (const ListPtr psList){
  if ( NULL == psList ){
    reportError;
  }
  return psList->numElements;
}

/****************************************************************************
 Function:    	lstIsEmpty

 Description: 	Determine whether the list is empty 

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	True if the list is empty, false otherwise
 ****************************************************************************/
bool lstIsEmpty(const ListPtr psList){

  if ( NULL == psList ){
    reportError;
  }
  bool bIsEmpty = false;
  if (psList->numElements == 0) {
    bIsEmpty = true;
  }

  return bIsEmpty;
}

/****************************************************************************
 Function:    	lstHasCurrent

 Description: 	Determines if Current is null or not

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	True if the Current is not null, false otherwise
 ****************************************************************************/
bool lstHasCurrent (const ListPtr psList){
  bool bHasCurrent = true;

  if ( NULL == psList ){
    reportError;
  }
  
  if (psList->psCurrent == NULL) {
    bHasCurrent = false;
  }

  return bHasCurrent;
}
/****************************************************************************
 Function:    	lstPeek

 Description: 	Return the data within Current

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	True if the list is empty, false otherwise
 ****************************************************************************/
void *lstPeek (const ListPtr psList, void *pBuffer, int size){
  
  if (NULL == psList){
    reportError;
  }
  
  if (NULL == pBuffer ){
    reportError;
  }
  
  if ((lstHasCurrent(psList))){
   memcpy (pBuffer, psList->psCurrent->pData, size);
  }
  else {
    pBuffer = NULL;
  }

  return pBuffer;
}

/****************************************************************************
 Function:    	lstFirst

 Description: 	Assign current to the first element

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
void lstFirst (ListPtr psList){
  if (NULL == psList){
    reportError;
  }
  psList->psCurrent = psList->psFirst;
}

/****************************************************************************
 Function:    	lstNext

 Description: 	Assign current to the next element

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
void lstNext (ListPtr psList){
  if (NULL == psList){
    reportError;
  }
 
  psList->psCurrent = psList->psCurrent->psNext;
  
  
}

/****************************************************************************
 Function:    	lstLast

 Description: 	Assign current to the last element

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
void lstLast (ListPtr psList){
  if (NULL == psList){
    reportError;
  }
  psList->psCurrent = psList->psLast;
}
/****************************************************************************
 Function:    	lstInsertAfter

 Description: 	Insert a new element and data

 Parameters:  	psList  - Pointer to a list
                pBuffer - void pointer 
                size    - Size of memory allocated
 
 Returned:    	None
 ****************************************************************************/
void lstInsertAfter (ListPtr psList, const void *pBuffer, int size) {
  ListElementPtr psListElement;
  
  if ( NULL == pBuffer ){
    reportError;
  }
  
  if (NULL == psList){
    reportError;
  }
 
  psListElement = malloc (sizeof (ListElement));
  psListElement->pData = NULL;
  psListElement->psNext = NULL;
  
  if (psList->psFirst == NULL ) {
    psList->psFirst = psListElement;
    psList->psCurrent = psListElement;
    psList->psLast = psListElement;
    psList->psFirst->psNext = NULL;
  }
  else if (psList->psCurrent->psNext == NULL){
    psList->psLast = psListElement;
    psList->psCurrent->psNext = psListElement;
    if (psList->psCurrent == psList->psFirst){
      psList->psFirst->psNext = psListElement;
    }
    psList->psCurrent = psListElement;
  }
  else{
    psListElement->psNext = psList->psCurrent->psNext;
    psList->psCurrent->psNext = psListElement;
  }

  psList->numElements++;
  psList->psCurrent = psListElement;
  psListElement->pData = malloc(size);
  if (psListElement == NULL || psListElement->pData == NULL){
    reportError;
  }
  memcpy (psListElement->pData, pBuffer, size);
}

/****************************************************************************
 Function:    	lstDeleteCurrent

 Description: 	Delete the allocated data for current and update next

 Parameters:  	psList  - Pointer to a list
                pBuffer - void pointer 
                size    - Size of memory allocated
 
 Returned:    	None
 ****************************************************************************/
void *lstDeleteCurrent (ListPtr psList, void *pBuffer, int size){
  ListElementPtr psTempElement = NULL,
                 psTemp = NULL;
  bool bLastList = true;

  if (NULL == psList) {
    reportError;
  }

  if ( NULL == pBuffer ){
    reportError;
  }

  
  if(!(lstIsEmpty(psList))){
    memcpy (pBuffer, psList->psCurrent->pData, size);

    if (psList->psCurrent == psList->psFirst){ 

      if(psList->psCurrent->psNext==NULL){
        free (psList->psCurrent->pData);
        psList->psCurrent->pData =NULL;
        psList->psCurrent->psNext =NULL;
        free (psList->psCurrent);
        psList->psFirst =NULL;
        psList->psCurrent =NULL;
      }
      else{
        psTempElement = psList->psCurrent;
        psList->psFirst = psList->psCurrent->psNext;
        free (psTempElement->pData);
        free (psTempElement);
        lstFirst (psList);
       
      }
    }
    else if (psList->psCurrent->psNext == NULL && psList->psCurrent == 
            psList->psLast){
            psTempElement = psList->psCurrent;
            lstFirst (psList);
      for (int i = 0; i < lstSize(psList) && bLastList == true; i++){
        if(psList->psCurrent->psNext == psTempElement){
          
          psList->psLast = psList->psCurrent;
          psList->psCurrent->psNext = NULL;
      
          free (psTempElement->pData);
          free (psTempElement);
          
          bLastList = false;
          lstLast(psList);
        }
        if (bLastList){
          lstNext(psList);
        }
      }
    }
    else {
      psTemp = psList->psCurrent->psNext;
      psTempElement = psList->psCurrent;
      lstFirst (psList);
      for (int i = 0; i < lstSize(psList)&& bLastList==true;i++){
        if (psList->psCurrent->psNext==psTempElement){
          psList->psCurrent->psNext = psTemp;
          free (psTempElement->pData);
          psTempElement->pData=NULL;
          psTempElement->psNext=NULL;
          free (psTempElement);
          psTempElement=NULL;
          
          bLastList =false;
        }
        if (bLastList){
          lstNext(psList);
        }
      }
    }
  }
  psList->numElements--;
  return pBuffer;
}


/****************************************************************************
 Function:    	lstInsertBefore

 Description: 	Insert an element before current

 Parameters:  	psList  - Pointer to a list
                pBuffer - void pointer 
                size    - Size of memory allocated
 
 Returned:    	None
 ****************************************************************************/
void lstInsertBefore (ListPtr psList, const void *pBuffer, int size){
  ListElementPtr psListElement, psTempElement;
  bool bWalk = false;



  if ( NULL == pBuffer ){
    reportError;
  }
  
  if (NULL == psList){
    reportError;
  }
 
  psListElement = malloc (sizeof (ListElement));
  psListElement->pData = NULL;
  psListElement->psNext = NULL;
  psListElement->pData= (void*) malloc(size);
  memcpy (psListElement->pData, pBuffer, size);

  
  if (psList->psFirst == NULL) {
    psList->psFirst = psListElement;
    psList->psCurrent = psListElement;
    psList->psLast = psListElement;
    psList->psFirst->psNext = NULL;
  }
  else if (psList->psCurrent == psList->psFirst){
    psListElement->psNext = psList->psFirst;
    psList->psFirst = psListElement;
    psList->psCurrent = psListElement;
    if (psList->psCurrent->psNext == NULL){
      psList->psLast = psList->psCurrent;
    }

  }
  else{
    psTempElement = psList->psCurrent;
    lstFirst (psList);
    for (int i = 0; i <(lstSize(psList)) && bWalk == false; i++){

      if (psList->psCurrent->psNext == psTempElement){

        psListElement->psNext = psTempElement;
        psList->psCurrent->psNext = psListElement;
        psList->psCurrent = psListElement;
        bWalk = true;
      }
      if(!(bWalk)){
        lstNext (psList);
      }
    }

  }
  
  psList->numElements++;

}

/****************************************************************************
 Function:    	lstUpdateCurrent

 Description: 	Update the current nodes data

 Parameters:  	psList  - Pointer to a list
                pBuffer - void pointer 
                size    - Size of memory allocated
 
 Returned:    	None
 ****************************************************************************/
void lstUpdateCurrent (ListPtr psList, const void *pBuffer,int size) {
  if ( NULL == pBuffer ){
    reportError;
  }
  
  if (NULL == psList){
    reportError;
  }
  free (psList->psCurrent->pData);
  psList->psCurrent->pData = (void*) malloc (size);
  if (psList->psCurrent->pData == NULL){
    reportError;
  }
  memcpy (psList->psCurrent->pData, pBuffer, size);
}

/****************************************************************************
 Function:    	lstReverse

 Description: 	Reverses the elements

 Parameters:  	psList  - Pointer to a list
 
 Returned:    	None
 ****************************************************************************/
// void lstReverse(ListPtr psList) {
//   List sReverseList;
//   void *pBuffer;
//   lstCreate(&sReverseList);
//   lstFirst(psList);
//   for(int i = 0; i < lstSize(psList); i++){
//     lstPeek(psList,pBuffer,sizeof(psList->psCurrent->pData));
//     lstInsertBefore(&sReverseList, pBuffer, 
//                     sizeof(psList->psCurrent->pData));
    
//     lstNext(psList);
    
//   }
//   lstTerminate(psList);
//   psList = &sReverseList;
// }