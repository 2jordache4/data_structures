/**************************************************************************
 File name:  plane.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Create the functions for a plane
 *************************************************************************/
#include "../../ListADT/include/list.h"
#include "../include/plane.h"
#include <stdio.h>
#include <stdlib.h>


/****************************************************************************
 Function:    	planeCreate

 Description:   Create a plane

 Parameters:  	psPlane   - a plane pointer
                type      - L, T, or U
                beginTime - the current turn 
 
 Returned:    	None
 ****************************************************************************/
void planeCreate (PlanePtr psPlane, char type, int beginTime)
{
  if (NULL == psPlane)
  {
    reportError;
  }
  psPlane->type = type;
  psPlane->beginTime = beginTime;
}

/****************************************************************************
 Function:    	planeTerminate

 Description:   Terminate a plane

 Parameters:  	psPlane - A plane pointer
 
 Returned:    	None
 ****************************************************************************/
void planeTerminate (PlanePtr psPlane) 
{
  if (NULL == psPlane)
  {
    reportError;
  }
  psPlane->beginTime = -1;
  psPlane->type = 'T';
}

/****************************************************************************
 Function:    	planeGetType

 Description:   Return the plane type 

 Parameters:  	psPlane - A plane pointer
 
 Returned:    	char - Returns the plane type
 ****************************************************************************/
char planeGetType (PlanePtr psPlane)
{
  if (NULL == psPlane)
  {
    reportError;
  }
  return psPlane->type;
}

/****************************************************************************
 Function:    	planeSetCrashType

 Description:   Change the plane type to crash

 Parameters:  	psPlane - A plane pointer
 
 Returned:    	char - Returns the plane type
 ****************************************************************************/
void planeSetEmergencyType (PlanePtr psPlane)
{
  if (NULL == psPlane)
    {
      reportError;
    }
  psPlane->type = 'E';
}
/****************************************************************************
 Function:    	planeGetBeginTime

 Description:   Return the plane beingTime 

 Parameters:  	psPlane - A plane pointer
 
 Returned:    	char - Returns the plane type
 ****************************************************************************/
int planeGetBeginTime (PlanePtr psPlane)
{
  if (NULL == psPlane)
  {
    reportError;
  }
  return psPlane->beginTime;
}