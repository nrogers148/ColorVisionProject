#ifndef COLORS_H
#define COLORS_H
#include <iostream>

using namespace std;

/*You could make it an internal function and call it as part of the constructor
That way you have the conversion happen automatically as soon as you create a color object*/
class Colors {
  private:
  int id;
  double red;
  double green;
  double blue;

  void lineartoCIE ();
  void conversionCalculations();
  
  public:
  double userRed;
  double userGreen;
  double userBlue;
  double colorX;
  double colorY;

  Colors();

  Colors(int id,double red, double green, double blue);

  int getID();
  int getRed();
  int getGreen();
  int getBlue();
  

  void setRed(double red);
  void setGreen(double green);
  void setBlue(double blue);
  void setID(int id);


};

#endif