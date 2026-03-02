/**************************************************************************
 File name:  pqueue.c
 Author:     Jordan Cousineau
 Date:       10/19/2022
 Class:      CS300
 Assignment: PriorityQueueADT
 Purpose:    
 *************************************************************************/
#include "../include/pqueue.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function:    	pqueueCreate

 Description:   Create an empty Priority Queue using ListADT

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
extern void pqueueCreate (PriorityQueuePtr psQueue)
{
  if (NULL == psQueue){
    reportError;
  }
  lstCreate (&(psQueue->sTheList));
}

/****************************************************************************
 Function:    	pqueueTerminate

 Description:   Terminate an empty Priority Queue 

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
extern void pqueueTerminate (PriorityQueuePtr psQueue)
{
  if (NULL == psQueue){
   reportError;
  }
  PriorityQueueElement pqElement;
  int pqSize = pqueueSize(psQueue);

  if (lstIsEmpty(&(psQueue->sTheList))){
    lstTerminate (&(psQueue->sTheList));
  }
  else{
      lstFirst (&(psQueue->sTheList));
    for (int i = 0; i < pqSize; i++){
      lstPeek (&(psQueue->sTheList), &pqElement, sizeof (PriorityQueueElement));
      free (pqElement.pData);
      lstNext(&(psQueue->sTheList));
    }
    lstTerminate (&(psQueue->sTheList));
  }
}

/****************************************************************************
 Function:    	pqueueSize

 Description:   Determine the size of pqueue based off the size in list 

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
extern int pqueueSize (const PriorityQueuePtr psQueue)
{
  if (NULL == psQueue){
   reportError;
  }
  return lstSize (&(psQueue->sTheList));
}

/****************************************************************************
 Function:    	pqueueIsEmpty

 Description:   Determine the emptiness of pqueue based off the size in list 

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	True if empty, false if not
 ****************************************************************************/
extern bool pqueueIsEmpty (const PriorityQueuePtr psQueue)
{
  if (NULL == psQueue){
   reportError;
  }
  return lstIsEmpty (&(psQueue->sTheList));
}

/****************************************************************************
 Function:    	pqueueEnqueue

 Description:   Add a new element in the list that is an pq element

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement
                priority  - The priority queue priority
 
 Returned:    	None
 ****************************************************************************/
void pqueueEnqueue (PriorityQueuePtr psQueue, const void *pBuffer, int size,
                    int priority)
{
  if ( NULL == pBuffer ){
    reportError;
  }
  if (NULL == psQueue){
   reportError;
  }

  PriorityQueueElement pqElement;
  PriorityQueueElement pqTemp;
  bool bElement = false;
  int pqSize;

  pqTemp.pData = malloc ((size));
  pqTemp.priority = priority;
  memcpy (pqTemp.pData, pBuffer, size);

  if (pqueueIsEmpty ((psQueue))){
    lstInsertAfter (&(psQueue->sTheList), &pqTemp, 
                     sizeof (PriorityQueueElement));
    bElement = true;
  }
  else {
    lstFirst (&(psQueue->sTheList));

    pqSize = pqueueSize(psQueue);

    for(int i = 0; i <pqSize && bElement == false; i++){
      lstPeek (&(psQueue->sTheList), &pqElement, sizeof (PriorityQueueElement));

      if (pqTemp.priority < pqElement.priority){
        lstInsertBefore (&(psQueue->sTheList), &pqTemp,
                          sizeof (PriorityQueueElement));
        bElement = true;
      }
      if (!(bElement)){
        lstNext (&(psQueue->sTheList));
      }
    }
  }
  if (!(bElement)){
    lstLast (&(psQueue->sTheList));
    lstInsertAfter (&(psQueue->sTheList), &pqTemp,
                    sizeof (PriorityQueueElement));
  }
  lstFirst(&(psQueue->sTheList));
}

/****************************************************************************
 Function:    	pqueueDequeue

 Description:   Delete a new element in the list that is a pq element

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement
                priority  - The priority queue priority
 
 Returned:    	None
 ****************************************************************************/
void *pqueueDequeue (PriorityQueuePtr psQueue, void *pBuffer,
														int size, int  *pPriority)
{
  if ( NULL == pBuffer ){
    reportError;
  }
  if (NULL == psQueue){
   reportError;
  }
  if (NULL == pPriority){
    reportError;
  }

  PriorityQueueElement pqElement;

  if (lstIsEmpty (&(psQueue->sTheList))){
    reportError;
  }
  else{
    lstFirst (&(psQueue->sTheList));
    lstDeleteCurrent (&(psQueue->sTheList), &pqElement, 
                     sizeof (PriorityQueueElement));

    *pPriority = pqElement.priority;

    memcpy (pBuffer, pqElement.pData, size);
    free (pqElement.pData);
  }

  return pBuffer;
}
/****************************************************************************
 Function:    	pqueuePeek

 Description:   Will return the pData within the current lists pqElement

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement
                priority  - The priority queue priority
 
 Returned:    	pBuffer
 ****************************************************************************/
void *pqueuePeek (PriorityQueuePtr psQueue, void *pBuffer, int size,
                  int *priority)
{
  if ( NULL == pBuffer ){
    reportError;
  }
  if (NULL == psQueue){
   reportError;
  }

  PriorityQueueElement pqElement;

  lstFirst (&(psQueue->sTheList));
  lstPeek (&(psQueue->sTheList), &pqElement, sizeof (PriorityQueueElement));

  *priority = pqElement.priority;
  memcpy (pBuffer,pqElement.pData, size);
  return pBuffer;
}

/****************************************************************************
 Function:    	pqueueChangePriority

 Description:   Will change all of PQs elements by the same amount

 Parameters:  	psQueue - Pointer to a queue
                change  - The amount to increase the priority
 
 Returned:    	None
 ****************************************************************************/
void pqueueChangePriority (PriorityQueuePtr psQueue, int change)
{
  if (NULL == psQueue){
   reportError;
  }
  PriorityQueueElement pqElement;
  
  if (!(lstIsEmpty(&(psQueue->sTheList)))){
    lstFirst (&(psQueue->sTheList));
    for (int i = 0; i < lstSize (&(psQueue->sTheList)); i++){
      lstPeek (&(psQueue->sTheList), &pqElement, sizeof (PriorityQueueElement));
      pqElement.priority+=change;
      lstUpdateCurrent (&(psQueue->sTheList), &pqElement.priority, 
                       sizeof (PriorityQueueElement));
      lstNext (&(psQueue->sTheList));
    }
  }
  lstFirst(&(psQueue->sTheList));
}