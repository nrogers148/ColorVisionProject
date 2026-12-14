#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include <iostream>
#include <string>

void intro ();
Colors colorGather (int&);
string batchFileGather ();
double RGBtoLinear (double);
double angleFormula (Colors, Colors, double*);
double lightCompare (double, double);
double lightCheck (double, double, double);
string determineColor (Colors);
void colorSuggest (string, string, char);

void goodMatch (Colors, Colors);
void midMatch (Colors, Colors);
void badMatch (Colors, Colors);

void comparison (Colors, Colors, Colors,char);

#endif