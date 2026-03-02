/**************************************************************************
 File name:  airport.h
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Header File for the airport
 *************************************************************************/

#ifndef AIRPORT_H_
#define AIRPORT_H_


#include "../include/runway.h"
#include "../include/plane.h"
#include "../include/stats.h"
#include "../../PriorityQueueADT/include/pqueue.h"
#include "../../QueueADT/include/queue.h"
#include <stdio.h>
#include <stdlib.h>

//*************************************************************************
// User-defined types
//*************************************************************************
typedef struct Airport *AirportPtr;
typedef struct Airport 
{
  Runways runway;
  PriorityQueue LandPlanes;
  Queue TakeoffPlanes;
} Airport;



/**************************************************************************
*    								Allocation and Deallocation
**************************************************************************/
extern void airportCreate(AirportPtr psAirport);
// results: airport will be created

extern void airportTerminate(AirportPtr psAirport);
// results: airport will be terminated

/**************************************************************************
*    								Enqueue, Dequeue, Change Fuel
**************************************************************************/
extern void airportEnqueueTPlanes (AirportPtr psAirport, PlanePtr psPlane, 
                                   StatsPtr psStats, int beginTime);
// results: enqueue a plane into the queue

extern void airportEnqueueLPlanes (AirportPtr psAirport, PlanePtr psPlane, 
                                  StatsPtr psStats, int fuel, int beginTime);
// results: enqueue a plane into the priority queue

extern void airportDequeueTPlanes (AirportPtr psAirport, PlanePtr psPlane,
                                   StatsPtr psStatsd, int turn);
// results: Dequeue a plane from the queue

extern void airportDequeueLPlanes (AirportPtr psAirport, PlanePtr psPlane, 
                                   StatsPtr psStats, int fuel, int turn);
// results: Dequeue a plane from the priority queue

extern void airportDecreaseFuel (AirportPtr psAirport);
// result: decrease the fuel for a plane in the priority queue

extern int airportFuelPeek (AirportPtr psAirport, PlanePtr psPlane);
// result: return the fuel value of the plane

/**************************************************************************
*    								    Getting the (P)Queue Status
**************************************************************************/

extern bool airportIsEmptyQueue (AirportPtr psAirport);
// result: true if empty, false if not

extern int  airportGetQueueSize (AirportPtr psAirport);
// result: return the size of the queue

extern bool airportIsEmptyPQueue (AirportPtr psAirport);
// result: true if empty, false if not

extern int  airportGetPQueueSize (AirportPtr psAirport);
// result: return the size of the pqueue

/**************************************************************************
*    								Airport Runway Functions
**************************************************************************/
extern void airportUnsetRunway (AirportPtr psAirport);
// result: sets the runway isUsed back to false

extern bool airportGetRunwayIsUsed (AirportPtr psAirport, int position);
// result: returns the status of isUsed for a position

/**************************************************************************
*    								          Formatting
**************************************************************************/
extern void airportOutputTitle();
// result: print out the title

extern void airportPrintTurn(int turn);
// result: print the turn

extern void airportPrintTakeOff (int takeoff);
// result: print take off for the turn

extern void airportPrintLand (int land);
// result: print land for the turn

extern void airportPrintFuel(int fuel);
// result: print individual Fuel for the turn

extern void airportPrintFuels(int fuel1, int fuel2, int fuel3);
// result: print fuels for the turn

extern void airportPrintRunwayType (AirportPtr psAirport);
// result: print types 

extern void airportPrintCrashes (int crash);
// result: print the amount of crashes for a turn

extern void airportPrintQueueAmount (AirportPtr psAirport);
// result: print the amount of planes in the queue

extern void airportPrintPqueueAmount (AirportPtr psAirport);
// result: print the amount of planes in the pqueue

extern void airportPrintRow (int turn, int takeoff, int land, 
                             AirportPtr psAirport, int fuel1, 
                             int fuel2, int fuel3, StatsPtr psStats);
// result: print row for the turn


#endif /* AIRPORT_H_ */