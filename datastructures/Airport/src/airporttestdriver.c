/**************************************************************************
 File name:  airporttestdriver.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Test every single function i have made
 *************************************************************************/
#include "../include/plane.h"
#include "../include/runway.h"
#include "../include/airport.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


/****************************************************************************
 Function: 	 	success

 Description: print a success message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void success (char * szStr)
{
	printf ("SUCCESS: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	failure

 Description: print a failure message

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void failure (char * szStr)
{
	printf ("FAILURE: %s\n", szStr);
}

/****************************************************************************
 Function: 	 	assert

 Description: if the expression is true, assert success; otherwise, assert
 	 	 	 	 	 	 	failure

 Parameters:	szStr - the message to print

 Returned:	 	none
 ****************************************************************************/
static void assert (bool bExpression, char *pTrue, char *pFalse)
{
	if (bExpression)
	{
		success (pTrue);
	}
	else
	{
		failure (pFalse);
	}
}


/****************************************************************************
 Function: 	 	main

 Description: test all the functionality of the airport

 Parameters:	none

 Returned:	 	none
 ****************************************************************************/
 
 int main (){
  Plane sThePlane;
  Runways sTheRunway;
  Airport sTheAirport;
  const char TAKEOFF = 'T', LAND = 'L';
  int beginTime = 1;

  puts ("Program Start Plane\n");

  planeCreate(&sThePlane, TAKEOFF, beginTime);
  success("Takeoff Plane Created");
  assert(planeGetType(&sThePlane)=='T', "Plane Type is Correct",
                                        "Plane Type Incorrect");
  assert(planeGetBeginTime(&sThePlane)== 1, "Plane Time is Correct",
                                            "Plane Time Incorrect");

  planeTerminate(&sThePlane);
  success("Takeoff Plane Terminated\n");

  planeCreate(&sThePlane, LAND, beginTime);
  success("Land Plane Created");
  assert(planeGetType(&sThePlane)=='L', "Plane Type is Correct",
                                        "Plane Type Incorrect");
  assert(planeGetBeginTime(&sThePlane)== 1, "Plane Time is Correct",
                                            "Plane Time Incorrect");

  planeTerminate(&sThePlane);
  success("Takeoff Plane Terminated\n");

  puts ("Program End Plane\n");

  /**************************************************************************
  **************************************************************************/

  puts ("Program Start Runway\n");

  runwayCreate(&sTheRunway);
  success("Runway Created");

  for (int i = 0; i < SIZE; i++)
  {
    planeCreate(&sThePlane, 'L', beginTime);
    runwayAddPlane(&sTheRunway, &sThePlane);
    assert(runwayGetIsUsed(&sTheRunway, i), "Runway IsUsed is Correct",
                                            "Runway isUsed is Incorrect");
    assert(runwayGetType(&sTheRunway, i) == 'L', "Runway Type is Correct",
                                            "Runway Type is Incorrect");                             
  }
   for (int i = (SIZE - 1); i >= 0; i--)
  {
    runwaySubtractPlane(&sTheRunway, i);
    assert(runwayGetIsUsed(&sTheRunway, i), "Runway IsUsed is Correct",
                                            "Runway isUsed is Incorrect");
    assert(runwayGetType(&sTheRunway, i) == '-', "Runway Type is Correct",
                                            "Runway Type is Incorrect");                                     
  }

  // ERROR CHECKING
  // runwaySubtractPlane(&sTheRunway, 3);
  // runwaySubtractPlane(&sTheRunway, -1);  
  for (int i = 0; i < SIZE; i++){
    assert(!(runwayUnsetIsUsed(&sTheRunway, i)), "Runway IsUsed is Correct",
                                              "Runway isUsed is Incorrect");
  }
  planeCreate(&sThePlane, TAKEOFF, 4);
  runwayAddPlane(&sTheRunway, &sThePlane);
  planeCreate(&sThePlane, LAND, 3);
  runwayAddPlane(&sTheRunway, &sThePlane);
  runwaySubtractPlane(&sTheRunway,runwayFindType(&sTheRunway, LAND));
  runwaySubtractPlane(&sTheRunway,runwayFindType(&sTheRunway, TAKEOFF));
  runwaySubtractPlane(&sTheRunway,runwayFindType(&sTheRunway, LAND));

  runwayTerminate(&sTheRunway);
  success("Runway Terminated");

  puts ("Program End Runway\n");

  /**************************************************************************
  **************************************************************************/

  puts ("Program Start Airport\n");

  airportCreate(&sTheAirport);
  success("Airport Created");

  airportTerminate(&sTheAirport);
  success("Airport Terminated");

  puts ("Program End Airport\n");

  airportOutputTitle();
  airportPrintRow(1,3,3,&sTheAirport,1,2,3,0);

  return EXIT_SUCCESS;

 }