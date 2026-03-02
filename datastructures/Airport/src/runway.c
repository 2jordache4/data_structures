/**************************************************************************
 File name:  Runway.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Create the functions for a Runways
 *************************************************************************/
#include "../include/runway.h"
#include "../include/plane.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function:    	RunwayCreate

 Description:   Create a Runways array

 Parameters:  	psRunways   - a Runways pointer
 
 Returned:    	None
 ****************************************************************************/
void runwayCreate (RunwaysPtr psRunways)
{
  if (NULL == psRunways)
  {
    reportError;
  }
  for(int i = 0; i<SIZE; i++){
    psRunways->Runways[i].type = '-';
    psRunways->Runways[i].isUsed = false;
  }
  }

/****************************************************************************
 Function:    	RunwayTerminate

 Description:   Terminate a Runways array

 Parameters:  	psRunways   - a Runways pointer
 
 Returned:    	None
 ****************************************************************************/
void runwayTerminate (RunwaysPtr psRunways)
{
  if (NULL == psRunways)
  {
    reportError;
  }
  for(int i = 0; i<SIZE; i++){
    psRunways->Runways[i].type = '-';
    psRunways->Runways[i].isUsed = false;
  }
}

/****************************************************************************
 Function:    	RunwayGetType

 Description:   Return a Runways array element char

 Parameters:  	psRunways   - a Runways pointer
                position   - array element
 
 Returned:    	char in element
 ****************************************************************************/
char runwayGetType (RunwaysPtr psRunways, int position)
{
  if (NULL == psRunways)
  {
    reportError;
  }
  if (position > SIZE - 1){
    reportError;
  }
  return psRunways->Runways[position].type;
}

/****************************************************************************
 Function:    	RunwayFindType

 Description:   Find a Runways array element char

 Parameters:  	psRunways   - a Runways pointer
                char       - type looking for
 
 Returned:    	the position of the char (the first available if multiple)
 ****************************************************************************/
int runwayFindType (RunwaysPtr psRunways, char type)
{
  int FOUND = -1;
  bool bFound = false;
  if (NULL == psRunways)
  {
    reportError;
  }
  for (int i = 0; i <SIZE; i++){
    if (runwayGetType(psRunways, i) == type && !(bFound))
    {
      FOUND = i;
      bFound = true;
    }
  }
  return FOUND;
}

/****************************************************************************
 Function:    	RunwayAddPlane

 Description:   Adds an element in the Runways Array

 Parameters:  	psRunways   - a Runways pointer
                sPlane     - pass in a plane 
 
 Returned:    	None
 ****************************************************************************/
void runwayAddPlane (RunwaysPtr psRunways, PlanePtr psPlane)
{
  if (NULL == psRunways)
  {
    reportError;
  }
  if (NULL == psPlane)
  {
    reportError;
  }
  bool bAdded = false;
  for (int i = 0; i < SIZE; i++)
  {
    if((!(runwayGetIsUsed(psRunways,i))) && (bAdded == false))
    {
      psRunways->Runways[i].type = planeGetType (psPlane);
      runwaySetIsUsed (psRunways,i);
      bAdded = true;
    }
  }
}

/****************************************************************************
 Function:    	RunwaysSubtractPlane

 Description:   Subtract an element in the Runways array

 Parameters:  	psRunways   - a Runways pointer
                position   - array element
 
 Returned:      None
 ****************************************************************************/
void runwaySubtractPlane (RunwaysPtr psRunways, int position)
{
  if (NULL == psRunways)
  {
    reportError;
  }
  if (position >= SIZE || position < -1){
    reportError;
  }
  if (!(position == -1))
  {
    psRunways->Runways[position].isUsed = true;
    psRunways->Runways[position].type = '-';
  }
  else 
  {
    //plane does not exist
  }
}

/****************************************************************************
 Function:    	RunwaysSetIsUsed

 Description:   Set the IsUsed member equal to true

 Parameters:  	psRunways   - a Runways pointer
                position   - array element
 
 Returned:    	true
 ****************************************************************************/
 bool runwaySetIsUsed(RunwaysPtr psRunways, int position) 
 {
  if (NULL == psRunways)
  {
    reportError;
  }
  if (position > SIZE){
    reportError;
  }
  return (psRunways->Runways[position].isUsed = true);
 }

 /****************************************************************************
 Function:    	RunwaysUnsetIsUsed

 Description:   Set the IsUsed member equal to false

 Parameters:  	psRunways   - a Runways pointer
                position   - array element
 
 Returned:    	false
 ****************************************************************************/
 bool runwayUnsetIsUsed(RunwaysPtr psRunways, int position) 
 {
  if (NULL == psRunways)
  {
    reportError;
  }
  if (position > SIZE){
    reportError;
  }
  psRunways->Runways[position].type = '-';
  return (psRunways->Runways[position].isUsed = false);
 }

 /****************************************************************************
 Function:    	RunwaysGetIsUsed

 Description:   Get the IsUsed member 

 Parameters:  	psRunways   - a Runways pointer
                position   - array element
 
 Returned:    	true if the Runways has been used, false otherwise
 ****************************************************************************/
 bool runwayGetIsUsed(RunwaysPtr psRunways, int position) 
 {
  if (NULL == psRunways)
  {
    reportError;
  }
  if (position > SIZE){
    reportError;
  }
  return (psRunways->Runways[position].isUsed);
 }