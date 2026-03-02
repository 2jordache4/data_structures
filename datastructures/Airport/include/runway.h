/**************************************************************************
 File name:		  runway.h
 Author:        jordan cousineau
 Date:          11/10/22
 Class:         CS300
 Assignment:    Airport Simulation
 Purpose:       This file defines the constants, data structures, and
                function prototypes for implementing a runway
 *************************************************************************/



#ifndef RUNWAY_H_
#define RUNWAY_H_
#define SIZE 3

#include <stdbool.h>
#include "../include/plane.h"


//*************************************************************************
// User-defined types
//*************************************************************************
typedef struct Runway *RunwayPtr;
typedef struct Runway
{
  char type;
  bool isUsed;
} Runway;
typedef struct Runways *RunwaysPtr;
typedef struct Runways
{
	Runway Runways [SIZE];
} Runways;



/**************************************************************************
*    								Allocation and Deallocation
**************************************************************************/
extern void runwayCreate (RunwaysPtr psRunways);
// results: runway can be created

extern void runwayTerminate (RunwaysPtr psRunways);
// results: terminate the runway

/**************************************************************************
*									Runway Getter and Setters
**************************************************************************/
extern char runwayGetType (RunwaysPtr psRunways, int position);
// results: returns a char value of user choice

extern int runwayFindType (RunwaysPtr psRunways, char type);
// results: searches the runway for a certain type, returns posisiton

/**************************************************************************
*									Adding a plane or Removing a plane
**************************************************************************/
extern void runwayAddPlane (RunwaysPtr psRunways, PlanePtr psPlane);
// results: adds a plane to the array

extern void runwaySubtractPlane (RunwaysPtr psRunways, int position);
// results: subtracts a plane from the array

/**************************************************************************
*									Checking the Status of isUsed
**************************************************************************/
extern bool runwaySetIsUsed (RunwaysPtr psRunways, int position);
// results: changes IsUsed to True

extern bool runwayUnsetIsUsed (RunwaysPtr psRunways, int position);
// results: changes IsUsed to False

extern bool runwayGetIsUsed (RunwaysPtr psRunways, int position);
// results: returns the status of IsUsed

#endif /* RUNWAY_H_ */