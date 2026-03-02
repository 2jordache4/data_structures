/**************************************************************************
 File name:   driverUtil.h
 Author:      Computer Science, Pacific University
 Date:        Sept 30, 2022
 Class:       CS 300
 Assignment:  Datastructures
 Purpose:     provide framework for testing
 *************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

extern void success (char * szStr);
extern void failure (char * szStr);
extern void assert (bool bExpression, char *pTrue, char *pFalse);