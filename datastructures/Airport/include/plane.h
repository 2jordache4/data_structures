/**************************************************************************
 File name:		  plane.h
 Author:        jordan cousineau
 Date:          11/10/22
 Class:         CS300
 Assignment:    Airport Simulation
 Purpose:       This file defines the constants, data structures, and
                function prototypes for implementing a plane data
 *************************************************************************/



#ifndef PLANE_H_
#define PLANE_H_

#include <stdbool.h>
#include "../../ListADT/include/list.h"

//*************************************************************************
// User-defined types
//*************************************************************************
typedef struct Plane *PlanePtr;
typedef struct Plane
{
	char type;
  int beginTime;
} Plane;

/**************************************************************************
*										Allocation and Deallocation
**************************************************************************/
extern void planeCreate (PlanePtr psPlane, char type, int beginTime);
// results: plane can be create

extern void planeTerminate (PlanePtr psPlane);
// results: terminate the plane

/**************************************************************************
*									Checking the type and beginTime
**************************************************************************/
extern char planeGetType (PlanePtr psPlane);
// results: Returns the plane type 

extern void planeSetEmergencyType (PlanePtr psPlane);
// results; sets the plane type to 'E'

extern int planeGetBeginTime (PlanePtr psPlane);
// results: Returns the begin

#endif /* PLANE_H_ */