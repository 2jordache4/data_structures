/**************************************************************************
 File name:  stats.h
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Header File for the stats
 *************************************************************************/
#include "../include/runway.h"
#include "../include/plane.h"
#include "../include/stats.h"
#include "../../PriorityQueueADT/include/pqueue.h"
#include "../../QueueADT/include/queue.h"
#include <stdio.h>
#include <stdlib.h>


/****************************************************************************
 Function:    	StatsCreate

 Description:   Initialize the Stats members

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsCreate (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }

  psStats->totalPlanes = 0;
  psStats->lPlanes = 0;
  psStats->tPlanes = 0;
  psStats->emergencyPlanes = 0;
  psStats->averageTtime = 0;
  psStats->averageLtime = 0;
  psStats->averageFlyTime = 0;
  psStats->crash = 0;
  psStats->totalCrash = 0;
}

/****************************************************************************
 Function:    	StatsTerminate

 Description:   Terminate the Stats members

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsTerminate (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }

  psStats->totalPlanes = 0;
  psStats->lPlanes = 0;
  psStats->tPlanes = 0;
  psStats->emergencyPlanes = 0;
  psStats->averageTtime = 0;
  psStats->averageLtime = 0;
  psStats->averageFlyTime = 0;
  psStats->crash = 0;
  psStats->totalCrash = 0;
}

/****************************************************************************
 Function:    	StatsIncreaseTotalPlanes

 Description:   increase the total planes that come through

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsIncreaseTotalPlanes (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }

  psStats->totalPlanes++;
}

/****************************************************************************
 Function:    	StatsIncreaseLPlanes

 Description:   increase the Land planes that come through

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsIncreaseLPlanes (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  psStats->lPlanes++;
  statsIncreaseTotalPlanes(psStats);
}

/****************************************************************************
 Function:    	StatsIncreaseTPlanes

 Description:   increase the Land planes that come through

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsIncreaseTPlanes (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  psStats->tPlanes++;
  statsIncreaseTotalPlanes(psStats);
}

/****************************************************************************
 Function:    	StatsTurnAverageT

 Description:   update the turn average

 Parameters:  	psStats   - a Stats pointer
                psPlane   - a plane pointer
                turn      - turn that simulator is on
 
 Returned:    	none
 ****************************************************************************/
void statsTurnAverageT (StatsPtr psStats, PlanePtr psPlane, int turn)
{
  if (NULL == psStats || NULL == psPlane)
  {
    reportError;
  }
  psStats->averageTtime += (turn - planeGetBeginTime(psPlane) + 1);
}

/****************************************************************************
 Function:    	StatsTurnAverageL

 Description:   update the turn average

 Parameters:  	psStats   - a Stats pointer
                psPlane   - a plane pointer
                turn      - turn that simulator is on
 
 Returned:    	none
 ****************************************************************************/
void statsTurnAverageL (StatsPtr psStats, PlanePtr psPlane, int turn)
{
  if (NULL == psStats || NULL == psPlane)
  {
    reportError;
  }
  psStats->averageLtime += (turn - planeGetBeginTime(psPlane) + 1);
}

/****************************************************************************
 Function:    	StatsFuelAverage

 Description:   update the fuel average

 Parameters:  	psStats   - a Stats pointer
                fuel      - returned fuel
 
 Returned:      none
 ****************************************************************************/
void statsFuelAverage (StatsPtr psStats, int fuel)
{
  if (NULL == psStats)
  {
    reportError;
  }
  psStats->averageFlyTime += fuel;
}

/****************************************************************************
 Function:    	StatsIncreaseCrash

 Description:   increase the crash planes come through for one turn

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsIncreaseCrash (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  // if (psStats->totalCrash == 0)
  // {
  //   psStats->crash += 1;
  //   psStats->totalCrash += 1;
  // }
  // else
  // {
  //   psStats->crash += psStats->crash;
  //   psStats->totalCrash += psStats->totalCrash;
  // }
  psStats->crash += 1;
  psStats->totalCrash += 1;
}

/****************************************************************************
 Function:    	StatsResetCrash

 Description:   reset the crash planes

 Parameters:  	psStats   - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsResetCrash (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  psStats->crash = 0;
}
/****************************************************************************
 Function:    	StatsIncreaseEmergencyPlanes

 Description:   increase the total emergency planes that land

 Parameters:  	psStats - a Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsIncreaseEmergencyPlanes (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }

  psStats->emergencyPlanes++;
}

/****************************************************************************
 Function:    	statsPrintTurnAverageL

 Description:   print the average Land planes waiting time

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintTurnAverageL (StatsPtr psStats)
{
   if (NULL == psStats)
  {
    reportError;
  }
  double average = psStats->averageLtime;
  double total = psStats->lPlanes;
  if (total == 0)
   {
    printf("Average landing waiting time: %d\n", 0);
   }
   else
   {
    printf ("Average landing waiting time: %g\n",
          (average/total));
   }
}

/****************************************************************************
 Function:    	statsPrintTurnAverageT

 Description:   print the average waiting time for takeoff

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintTurnAverageT (StatsPtr psStats)
{
   if (NULL == psStats)
  {
    reportError;
  }
   double average = psStats->averageTtime;
   double total = psStats->tPlanes;
   if (average == 0)
   {
    printf("Average takeoff waiting time: %d\n", 0);
   }
   else
   {
    printf ("Average takeoff waiting time: %g\n",
          (average/total));
   }
}

/****************************************************************************
 Function:    	statsPrintFuelAverage

 Description:   print the average fuel in air

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintFuelAverage (StatsPtr psStats)
{
   if (NULL == psStats)
  {
    reportError;
  }
   double average = psStats->averageFlyTime;
   double total = psStats->lPlanes;
   if (total == 0)
   {
    printf ("Average flying time remaining on landing: %d\n",0);
   }
   else
   {
    printf ("Average flying time remaining on landing: %g\n",
         (average/total));
   }
}

/****************************************************************************
 Function:    	statsPrintEmergency

 Description:   print the emergency stats

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintEmergency (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  printf ("Number of planes landing with zero fuel: %d\n",
   psStats->emergencyPlanes);
}
/****************************************************************************
 Function:    	StatsPrintCrash

 Description:   print the crash stats

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintCrash (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  printf("Number of crashes: %d\n", psStats->totalCrash);
}

/****************************************************************************
 Function:    	StatsPrintStats

 Description:   print the stats

 Parameters:  	psStats - Stats pointer
 
 Returned:    	None
 ****************************************************************************/
void statsPrintStats (StatsPtr psStats)
{
  if (NULL == psStats)
  {
    reportError;
  }
  printf("\n");
  statsPrintTurnAverageT(psStats);
  statsPrintTurnAverageL(psStats);
  statsPrintFuelAverage(psStats);
  statsPrintEmergency(psStats);
  statsPrintCrash(psStats);
  printf("\n\n");
}