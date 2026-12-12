#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <iostream>

void intro (char);
Colors colorGather (int&);
double RGBtoLinear (double);
double angleFormula (Colors, Colors, double, double);
void goodMatch (Colors, Colors);
void midMatch (Colors, Colors);
void badMatch (Colors, Colors);
double lightCheck (double, double, double);
double lightCompare (double, double);
void comparison (Colors,Colors,Colors,char);

#endif