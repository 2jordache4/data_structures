 /**************************************************************************
 File name:  queue.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: QueueADT
 Purpose:    Create the functions for a queue
 *************************************************************************/
#include "../include/queue.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function:    	queueCreate

 Description:   Create an empty Queue using Priority Queue

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
void queueCreate (QueuePtr psQueue){
    if (NULL == psQueue)
    {
        reportError;
    }

    pqueueCreate(&psQueue->sTheQueue);
}

/****************************************************************************
 Function:    	queueTerminate

 Description:   Terminate an empty Queue using Priority Queue

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
void queueTerminate (QueuePtr psQueue) {
    if(NULL == psQueue)
    {
        reportError;
    }
   pqueueTerminate(&psQueue->sTheQueue);
}

/****************************************************************************
 Function:    	queueSize

 Description:   Determine the size of pqueue based off the size in list 

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	None
 ****************************************************************************/
 int queueSize (const QueuePtr psQueue){
    if(NULL == psQueue)
    {
        reportError;
    }
    return pqueueSize(&psQueue->sTheQueue);
 }

 /****************************************************************************
 Function:    	queueIsEmpty

 Description:   Determine the emptiness of queue based off the size of pq

 Parameters:  	psQueue - Pointer to a queue
 
 Returned:    	True if empty, false if not
 ****************************************************************************/
 bool queueIsEmpty (const QueuePtr psQueue)
{
    if(NULL == psQueue)
    {
        reportError;
    }
   return pqueueIsEmpty(&psQueue->sTheQueue);
}

/****************************************************************************
 Function:    	queueEnqueue

 Description:   Add a new element in the list that is an pq element

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement

 Returned:    	None
 ****************************************************************************/
 void queueEnqueue (QueuePtr psQueue, const void *pBuffer, int size) 
 {
    if(NULL == psQueue)
    {
        reportError;
    }
    if(NULL == pBuffer)
    {
        reportError;
    }
            
    int priority = 0;
    pqueueEnqueue(&psQueue->sTheQueue,pBuffer,size, priority);
 }

 /****************************************************************************
 Function:    	queueDequeue

 Description:   Removes an element in the list that is an q element

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement
 
 Returned:    	None
 ****************************************************************************/
void *queueDequeue (QueuePtr psQueue, void *pBuffer, int size)
{
    if(NULL == psQueue)
    {
        reportError;
    }
    if(NULL == pBuffer)
    {
        reportError;
    }

    int priority = 0;
    if (!(pqueueIsEmpty(&psQueue->sTheQueue))) {
        pqueueDequeue(&psQueue->sTheQueue, pBuffer, size, &priority);
    }

    return pBuffer;
}

/****************************************************************************
 Function:    	queuePeek

 Description:   Takes a peek at an elements Data

 Parameters:  	psQueue   - Pointer to a queue
                pBuffer   - void pointer
                size      - size of pqElement
                priority  - The priority queue priority
 
 Returned:    	None
 ****************************************************************************/
void *queuePeek (QueuePtr psQueue, void *pBuffer, int size) {
    
    if (NULL == psQueue)
    {
        reportError;
    }
    if (NULL == pBuffer)
    {
        reportError;
    }
    int priority = 0;
    if (!(queueIsEmpty(psQueue))){
        pqueuePeek(&psQueue->sTheQueue, pBuffer, size, &priority);
    }

    return pBuffer;
}