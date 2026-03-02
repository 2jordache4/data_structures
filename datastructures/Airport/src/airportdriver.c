/**************************************************************************
 File name:  airportdriver.c
 Author:     Jordan Cousineau
 Date:       11/10/2022
 Class:      CS300
 Assignment: Airport Simulator
 Purpose:    Run the airport Simulator
 *************************************************************************/
#include "../include/plane.h"
#include "../include/runway.h"
#include "../include/stats.h"
#include "../include/airport.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

int main (int argc, char *argv[]) {

  FILE *pFile;
  Airport sTheAirport;
  Plane sThePlane;
  Stats Stats;
  int turn = 1, tPlanes = 0, lPlanes = 0, size = 0;
  int afuel[SIZE];
  const int START = 1, RESET = 20, ZERO = 0;
  bool bUsed = false;

  pFile = fopen (argv[1], "r");

  if (1 == argc)
  {
    printf ("No Data File Read\n");
    reportError;
  }
  else
  {
    fscanf (pFile, "%d %d %d %d %d", &tPlanes, &lPlanes, &afuel[0], &afuel[1],
            &afuel[2]);

    airportCreate (&sTheAirport);

    statsCreate (&Stats);

    while ( (!feof(pFile)) || (!(airportIsEmptyPQueue (&sTheAirport)) || 
            !(airportIsEmptyQueue (&sTheAirport)))) 
    {      
      for (int i = 0; i < lPlanes; i++)
      {
        airportEnqueueLPlanes (&sTheAirport, &sThePlane, &Stats, afuel[i], turn);
      }
        
      for (int j = 0; j < tPlanes; j++)
      {
        airportEnqueueTPlanes (&sTheAirport, &sThePlane, &Stats, turn);
      }

      airportDecreaseFuel (&sTheAirport);

      if (airportGetPQueueSize (&sTheAirport) >=  
          airportGetQueueSize (&sTheAirport))
      {
        size = airportGetPQueueSize (&sTheAirport);
      }
      else 
      {
        size = airportGetQueueSize (&sTheAirport);;
      }
      if (size < SIZE)
      {
        size = SIZE;
      }

      for (int k = 0; k < size ; k++)
      {
        bUsed = false;
        if (!(airportIsEmptyPQueue (&sTheAirport)))
        {
          if (airportFuelPeek (&sTheAirport, &sThePlane) == ZERO)
          {
            airportDequeueLPlanes (&sTheAirport, &sThePlane, &Stats,
                                      afuel[ZERO], turn);
            bUsed = true;
          }
          else if (airportGetQueueSize (&sTheAirport) <= 
                   airportGetPQueueSize (&sTheAirport))
          {
            airportDequeueLPlanes (&sTheAirport, &sThePlane, &Stats,
                                      afuel[ZERO], turn);
            bUsed = true;
          }

        }

        if (!(airportIsEmptyQueue (&sTheAirport)) && !(bUsed) )
        {
          airportDequeueTPlanes (&sTheAirport, &sThePlane, &Stats, turn);
        }

      }
      if (turn % RESET == ZERO || turn == START)
      {
        airportOutputTitle ();
      }

      airportPrintRow (turn,tPlanes, lPlanes, &sTheAirport, afuel[0], afuel[1],
                    afuel[2], &Stats);

      tPlanes = ZERO;
      lPlanes = ZERO;
      for (int i =0; i<SIZE; i++)
        {
          afuel[i] = 0;
        }

      if (!feof (pFile))
      {
        fscanf (pFile, "%d %d %d %d %d", &tPlanes, &lPlanes, &afuel[0], &afuel[1],
                &afuel[2]);
      }
      else
      {
        tPlanes = ZERO;
        lPlanes = ZERO;
        for (int i =0; i<SIZE; i++)
        {
          afuel[i] = 0;
        }
      }

      turn++;
      statsResetCrash (&Stats);
      airportUnsetRunway (&sTheAirport);

    }
    statsPrintStats (&Stats);
    airportTerminate (&sTheAirport);
    statsTerminate (&Stats);
    fclose (pFile);
  }
  return EXIT_SUCCESS;
}