#pragma once

#include <Arduino.h>

#define arrSize(arr) (sizeof(arr)/sizeof(arr[0]))
#define foreach(iterVar, arr) for(int iterVar=0; iterVar < arrSize(arr); iterVar++)

double configVar(String varName);

void setConfigVar(String varName, double val);

void updateDash();
