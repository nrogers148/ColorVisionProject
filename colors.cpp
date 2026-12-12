#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include "colors.h"
#include "functions.h"
using namespace std;

void Colors::lineartoCIE () {
  double color1X = 0.4124*red + 0.3576*green + 0.1805*blue;
  double color1Y = 0.2126*red + 0.7152*green + 0.0722*blue;
  double color1Z = 0.0193*red + 0.1192*green + 0.9505*blue;
  
  double total = color1X + color1Y + color1Z;
  colorX = color1X / total;
  colorY = color1Y / total;
}

//Function combining all calculations and offering result. RGB --> CIE
void Colors::conversionCalculations(){
  red = RGBtoLinear(userRed);
  green = RGBtoLinear(userGreen);
  blue = RGBtoLinear(userBlue);

  lineartoCIE();
}

int Colors::getID() {
  return id;
}

int Colors::getRed() {
  return red;
}

int Colors::getGreen(){
  return green;
}

int Colors::getBlue() {
  return blue;
}

void Colors::setRed(double newRed){
  red = newRed;
}

void Colors::setGreen(double newGreen){
  green = newGreen;
}
  
void Colors::setBlue(double newBlue) {
  blue = newBlue;
}
  
void Colors::setID(int newID) {
  id = newID;
}

//Basic Constructor
Colors::Colors(){
  id = 0;
  red = 255;
  green = 255;
  blue = 255;
  userRed = 255;
  userGreen = 255;
  userBlue = 255;
  colorX = 0;
  colorY = 0;
}

//Constructor
Colors::Colors(int inID, double inRed, double inGreen, double inBlue){
  userRed = inRed;
  userGreen = inGreen;
  userBlue = inBlue;
  id = inID;
  conversionCalculations();
}