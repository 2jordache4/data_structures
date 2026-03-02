/**************************************************************************
 File name:  airport.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Header File for the airport
 *************************************************************************/
#include "../include/airport.h"
#include <stdio.h>
#include <stdlib.h>

/****************************************************************************
 Function:    	airportCreate

 Description:   Create an airport

 Parameters:  	psAirport   - an aiport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportCreate(AirportPtr psAirport) 
{
  if (NULL == psAirport)
  {
    reportError;
  }
  runwayCreate(&(psAirport->runway));
  pqueueCreate(&(psAirport->LandPlanes));
  queueCreate(&(psAirport->TakeoffPlanes));
}

/****************************************************************************
 Function:    	airportTerminate

 Description:   Terminate an airport

 Parameters:  	psAirport   - an aiport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportTerminate(AirportPtr psAirport) 
{
  if (NULL == psAirport)
  {
    reportError;
  }
  runwayTerminate(&(psAirport->runway));
  pqueueTerminate(&(psAirport->LandPlanes));
  queueTerminate(&(psAirport->TakeoffPlanes));
}


/****************************************************************************
 Function:    	airportEnqueueTplanes

 Description:   Enqueue the takeoff planes into a queue

 Parameters:  	psAirport - Airport pointer
                psPlane   - Plane pointer (being passed in)
                psStats   - stats pointer
                beginTime - current turn to create a plane
 
 Returned:    	None
 ****************************************************************************/
void airportEnqueueTPlanes (AirportPtr psAirport, PlanePtr psPlane, 
                            StatsPtr psStats, int beginTime)
{
  if (NULL == psAirport || NULL == psPlane)
  {
    reportError;
  }
  planeCreate(psPlane, 'T', beginTime);
  queueEnqueue(&(psAirport->TakeoffPlanes), psPlane, sizeof(Plane));
  statsIncreaseTPlanes(psStats);
}

/****************************************************************************
 Function:    	airportEnqueueLplanes

 Description:   Enqueue the land planes into a priority queue

 Parameters:  	psAirport - Airport pointer
                psPlane   - Plane pointer (being passed in)
                psStats   - stats pointer
                fuel      - fuel read in from the file
                beginTime - current turn to create a plane
 
 Returned:    	None
 ****************************************************************************/
void airportEnqueueLPlanes (AirportPtr psAirport, PlanePtr psPlane,
                            StatsPtr psStats, int fuel, int beginTime)
{
  if (NULL == psAirport || NULL == psPlane)
  {
    reportError;
  }
  if (fuel!=0)
  {
    if (fuel == 1)
    {
      planeCreate(psPlane,'E', beginTime);
    }
    else{
      planeCreate(psPlane,'L',beginTime);
    }

    pqueueEnqueue(&(psAirport->LandPlanes), psPlane, sizeof(Plane), fuel);
    statsIncreaseLPlanes(psStats);
  }
}

/****************************************************************************
 Function:    	airportDequeueTplanes

 Description:   Dequeue the takeoff planes from a queue

 Parameters:  	psAirport - Airport pointer
                psPlane   - Plane pointer (being passed in)
                psStats   - stats pointer
                endTime   - current turn 
 
 Returned:    	None
 ****************************************************************************/
void airportDequeueTPlanes (AirportPtr psAirport, PlanePtr psPlane,
                            StatsPtr psStats, int endTime)
{
  if (NULL == psAirport || NULL == psPlane)
  {
    reportError;
  }
  bool bHappened = false;
  bool bRunway[SIZE];
  bRunway[0] = airportGetRunwayIsUsed(psAirport, 0);
  bRunway[1] = airportGetRunwayIsUsed(psAirport, 1);
  bRunway[2] = airportGetRunwayIsUsed(psAirport, 2);
  if (!(bHappened) && !(airportIsEmptyQueue(psAirport)))
  {
    if (!(bRunway[0]) || !(bRunway[1]) || !(bRunway[2]))
    {
      queueDequeue(&(psAirport->TakeoffPlanes), psPlane, sizeof(Plane));
      runwayAddPlane(&(psAirport->runway), psPlane);
      statsTurnAverageT (psStats, psPlane, endTime);
      bHappened = true;
    }
  }
}

/****************************************************************************
 Function:    	airportDequeueLplanes

 Description:   Dequeue the land planes from a priority queue

 Parameters:  	psAirport - Airport pointer
                psPlane   - Plane pointer (being passed in)
                psStats   - stats pointer
                fuel      - fuel acquired from the plane
                endTime   - current turn
 
 Returned:    	None
 ****************************************************************************/
void airportDequeueLPlanes (AirportPtr psAirport, PlanePtr psPlane, 
                            StatsPtr psStats, int fuel, int endTime)
{
  if (NULL == psAirport || NULL == psPlane)
  {
    reportError;
  }
  bool bRunway[SIZE];
  bRunway[0] = airportGetRunwayIsUsed(psAirport, 0);
  bRunway[1] = airportGetRunwayIsUsed(psAirport, 1);
  bRunway[2] = airportGetRunwayIsUsed(psAirport, 2);
  if (!(airportIsEmptyPQueue(psAirport)))
  {
      
    if (airportFuelPeek (psAirport, psPlane) == 0)
    {
      if (bRunway[0] && bRunway[1] && bRunway[2])
      {
        pqueueDequeue (&(psAirport->LandPlanes), psPlane, sizeof(Plane),&fuel);
        statsIncreaseCrash(psStats);
        statsFuelAverage (psStats, fuel);
        statsTurnAverageL (psStats, psPlane, endTime);
      }
      else
      {
        pqueueDequeue (&(psAirport->LandPlanes), psPlane, sizeof(Plane),&fuel);
        planeSetEmergencyType (psPlane);
        statsIncreaseEmergencyPlanes (psStats);
        runwayAddPlane (&(psAirport->runway), psPlane);
        statsFuelAverage (psStats, fuel);
        statsTurnAverageL (psStats, psPlane, endTime);
      }
    }
    else{
      if (!(bRunway[0]) || !(bRunway[1]) || !(bRunway[2]))
      {
        pqueueDequeue (&(psAirport->LandPlanes), psPlane, sizeof(Plane),&fuel);
        runwayAddPlane (&(psAirport->runway), psPlane);
        statsFuelAverage (psStats, fuel);
        statsTurnAverageL (psStats, psPlane, endTime);
      }
    }
  }
}

/****************************************************************************
 Function:    	airportDecreaseFuel

 Description:   Decreases the land planes fuel from a priority queue

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportDecreaseFuel (AirportPtr psAirport) 
{
  if (NULL == psAirport)
  {
    reportError;
  }
  pqueueChangePriority(&(psAirport->LandPlanes), -1);
}

/****************************************************************************
 Function:    	airportFuelPeek

 Description:   checks the fuel of the PQueue (Land)

 Parameters:  	psAirport - Airport pointer
                psPlane   - Plane Pointer
 
 Returned:    	Fuel value
 ****************************************************************************/
int airportFuelPeek (AirportPtr psAirport, PlanePtr psPlane)
{
  int fuel;
  pqueuePeek(&(psAirport->LandPlanes), psPlane, sizeof(Plane), &fuel);
  return fuel;
}

/****************************************************************************
 Function:    	airportIsEmptyQueue

 Description:   checks the emptiness of the Queue (take off)

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	True if empty
 ****************************************************************************/
bool airportIsEmptyQueue (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  return queueIsEmpty(&(psAirport->TakeoffPlanes));
}

/****************************************************************************
 Function:    	airportGetQueueSize

 Description:   checks the size of the Queue (take off)

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	value of the queue size
 ****************************************************************************/
int airportGetQueueSize (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  return queueSize(&(psAirport->TakeoffPlanes));
}

/****************************************************************************
 Function:    	airportIsEmptyPQueue

 Description:   checks the emptiness of the PQueue (Land)

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	True if empty
 ****************************************************************************/
bool airportIsEmptyPQueue (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  return pqueueIsEmpty(&(psAirport->LandPlanes));
}

/****************************************************************************
 Function:    	airportGetPQueueSize

 Description:   checks the emptiness of the PQueue (Land)

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	True if empty
 ****************************************************************************/
int airportGetPQueueSize (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  return pqueueSize(&(psAirport->LandPlanes));
}

/****************************************************************************
 Function:    	airportUnsetRunway

 Description:   resets the runway isused back to false

 Parameters:  	psAirport - Airport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportUnsetRunway (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  for (int i = 0; i < SIZE; i++)
  {
    runwayUnsetIsUsed(&(psAirport->runway), i);
  }
}

/****************************************************************************
 Function:    	airportGetRunwayStatus

 Description:   gets the runway isused 

 Parameters:  	psAirport - Airport pointer
                position  - runway array element
 
 Returned:    	True if isUsed is true, false otherwise
 ****************************************************************************/
bool airportGetRunwayIsUsed (AirportPtr psAirport, int position)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  return runwayGetIsUsed(&(psAirport->runway), position);
}

/****************************************************************************
 Function:    	airportOutputTitle

 Description:   Display the airport title

 Parameters:  	None
 
 Returned:    	None
 ****************************************************************************/
void airportOutputTitle()
{
  printf("     |           Planes Added            |      Runways      |   Queue  Lengths\n");

  printf("Time | Takeoff  Landing (Fuel Remaining) |  1   2   3  Crash | Takeoff  Landing\n");

  printf("---- | -------	------------------------ | --- --- --- ----- | -------	-------\n");
}

/****************************************************************************
 Function:    	airportPrintTurn

 Description:   Display the airport turn

 Parameters:  	turn  - the turn passed in through airport
 
 Returned:    	None
 ****************************************************************************/
void airportPrintTurn(int turn)
{
 
  printf ("%4d | ", turn);
  
}

/****************************************************************************
 Function:    	airportPrintTakeOff 

 Description:   Display the airport takeoff amount

 Parameters:  	takeoff  - the turn read through the txt
 
 Returned:    	None
 ****************************************************************************/
void airportPrintTakeOff (int takeoff)
{

  printf ("%7d ", takeoff);
  
}

/****************************************************************************
 Function:    	airportPrintLand

 Description:   Display the airport Land amount

 Parameters:  	takeoff  - the turn read through the txt
 
 Returned:    	None
 ****************************************************************************/
void airportPrintLand (int land)
{

  printf ("%8d | ", land);
  
}

/****************************************************************************
 Function:    	airportPrintFuel

 Description:   Display the airport fuel amount

 Parameters:  	fuel  - the turn read through the txt
 
 Returned:    	None
 ****************************************************************************/
void airportPrintFuel(int fuel)
{
  if (fuel == 0 )
  {
    printf ("%4c ",'-');
  }
  else 
  {
    printf ("%4d ", fuel);
  }
}

/****************************************************************************
 Function:    	airportPrintFuels

 Description:   Display the airport fuel amount

 Parameters:  	fuel1  - the fuel read through the txt
                fuel2  - the fuel read through the txt
                fuel3  - the fuel read through the txt
 
 Returned:    	None
 ****************************************************************************/
void airportPrintFuels(int fuel1, int fuel2, int fuel3)
{
  airportPrintFuel(fuel1);
  airportPrintFuel(fuel2);
  airportPrintFuel(fuel3);
  printf ("|");
}

/****************************************************************************
 Function:    	airportPrintRunwayType

 Description:   Display the airport runway array type

 Parameters:  	psAirport - airport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportPrintRunwayType (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  printf (" %2c ", runwayGetType(&(psAirport->runway),0));
  for (int i =1; i < SIZE; i++)
  {
  printf ("%3c ", runwayGetType(&(psAirport->runway),i));
  }
}

/****************************************************************************
 Function:    	airportPrintCrashes

 Description:   Display the airport crashes for the turn

 Parameters:  	crash - amount of crashes
 
 Returned:    	None
 ****************************************************************************/
void airportPrintCrashes (int crash)
{
  printf ("%6d | ", crash);
}

/****************************************************************************
 Function:    	airportPrintQueueAmount

 Description:   Display the airport queue for take off planes

 Parameters:  	psAirport - airport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportPrintQueueAmount (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }

  
  printf("%7d ", queueSize(&(psAirport->TakeoffPlanes)));
  
}

/****************************************************************************
 Function:    	airportPrintPqueueAmount

 Description:   Display the airport queue for take off planes

 Parameters:  	psAirport - airport pointer
 
 Returned:    	None
 ****************************************************************************/
void airportPrintPqueueAmount (AirportPtr psAirport)
{
  if (NULL == psAirport)
  {
    reportError;
  }

  printf("%8d\n", pqueueSize (&(psAirport->LandPlanes)));
  
}
/****************************************************************************
 Function:    	airportPrintRow

 Description:   Display the airport row

 Parameters:  	turn      - the turn the airport is on
                takeoff   - the amount of take off planes
                land      - the amount of land planes
                psAirport - airport pointer
                fuel1     - the fuel read through the txt
                fuel2     - the fuel read through the txt
                fuel3     - the fuel read through the txt
                psStats   - stats pointer
 
 Returned:    	None
 ****************************************************************************/
void airportPrintRow (int turn, int takeoff, int land, AirportPtr psAirport, 
                      int fuel1,int fuel2, int fuel3, StatsPtr psStats)
{
  if (NULL == psAirport)
  {
    reportError;
  }
  airportPrintTurn(turn);
  airportPrintTakeOff (takeoff);
  airportPrintLand (land);
  airportPrintFuels(fuel1, fuel2, fuel3);
  airportPrintRunwayType (psAirport);
  airportPrintCrashes (psStats->crash);
  airportPrintQueueAmount (psAirport);
  airportPrintPqueueAmount (psAirport);
}