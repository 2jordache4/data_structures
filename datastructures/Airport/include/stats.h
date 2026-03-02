/**************************************************************************
 File name:  stats.h
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Header File for the stats
 *************************************************************************/

#ifndef STATS_H_
#define STATS_H_


#include "../include/runway.h"
#include "../include/plane.h"
#include "../../PriorityQueueADT/include/pqueue.h"
#include "../../QueueADT/include/queue.h"
#include <stdio.h>
#include <stdlib.h>


//*************************************************************************
// User-defined types
//*************************************************************************
typedef struct Stats *StatsPtr;
typedef struct Stats
{
  int totalPlanes;
  int tPlanes;
  int lPlanes;
  int emergencyPlanes;
  int averageTtime;
  int averageLtime;
  int averageFlyTime;
  int crash;
  int totalCrash;
} Stats;

/**************************************************************************
*    								Allocation and Deallocation
**************************************************************************/
extern void statsCreate(StatsPtr psStats);
// result: create stats

extern void statsTerminate(StatsPtr psStats);
// result: terminate stats

/**************************************************************************
*    								      Calculate the Stats 
**************************************************************************/
extern void statsIncreaseTotalPlanes(StatsPtr psStats);
// result: increase total planes

extern void statsIncreaseLPlanes (StatsPtr psStats);
// result: increase Land planes

extern void statsIncreaseTPlanes (StatsPtr psStats);
// result: increase takeoff planes

extern void statsTurnAverageT (StatsPtr psStats, PlanePtr psPlane, int turn);
// result: add turn average (wait time) for one turn

extern void statsTurnAverageL (StatsPtr psStats, PlanePtr psPlane, int turn);
// result: add turn average (wait time) for one turn

extern void statsFuelAverage (StatsPtr psStats, int fuel);
// result: return fuel average

extern void statsIncreaseEmergencyPlanes (StatsPtr psStats);
// result: increase emergency planes

extern void statsIncreaseCrash (StatsPtr psStats);
// result: increase the crash for one turn

extern void statsResetCrash (StatsPtr psStats);
// result: reset the crash for one turn

/**************************************************************************
*    								      Print the Stats 
**************************************************************************/
extern void statsPrintTurnAverageL (StatsPtr psStats);
// result: print the average for L

extern void statsPrintTurnAverageT (StatsPtr psStats);
// result: print the average for T

extern void statsPrintFuelAverage (StatsPtr psStats);
// result: print the fuel average out

extern void statsPrintEmergency (StatsPtr psStats);
// result: print the number of emergency landings

extern void statsPrintCrash (StatsPtr psStats);
// result: print the crash output

extern void statsPrintStats (StatsPtr psStats);
// result: print out the stats


#endif /* STATS_H_ */