#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include "colors.h"
using namespace std;

double π = 3.14159265358979323846;

void intro (char  wantDefinition) {
  cout << "Hello and welcome to the Color Blindness Palette Checker!" << endl;
  cout << "Just input one of the available types of color blindness and 3 colors" << endl;
  cout << "and find out if your colors are visible to someone with that type of vision." << endl;
  
  do {
    cout << "Before continuing, would you like a brief definition of the three color blindness types this program uses?" << endl;
    cout << "(y/n): ";
    cin >> wantDefinition;

    if (wantDefinition == 'y' || wantDefinition == 'Y') {
      cout << "All right\n" << endl;
      cout << "Protanopia is also known as Red/Green color blindness, along with Deuteranopia." << endl << " People with ";
      cout << "these two types of color blindness struggle to differentiate between " << endl;
      cout << "reds, greens, browns, and oranges." << endl << endl;
      cout << "Tritanopia is also known as blue/yellow color blindness. People with" << endl;
      cout << " this kind of color blindness struggle to differentiate between blue," << endl;
      cout << " yellow, violet, red, blue, and green." << endl;
    }

    else if (wantDefinition == 'n' || wantDefinition == 'N') {
      cout << "All right, let's continue then." << endl;
    }

    else {
      cout << "Invalid entry" << endl << endl;
    }
  } while (wantDefinition != 'y' && wantDefinition != 'n' && wantDefinition != 'Y' && wantDefinition != 'N');
}

Colors colorGather (int& i) {
  double red;
  double green;
  double blue;
  i++;

  cout << "Color " << i << ":" << endl;
  cout << "   Red:";
  cin >> red;

  cout << "   Green:";
  cin >> green;

  cout << "   Blue:";
  cin >> blue;

  Colors color1(i,red,green,blue);

  return color1;
}

double RGBtoLinear (double r1) {
  r1 = r1/255;

  if (r1 < 0.04045) {
    r1 = r1/12.92;
  }
  
  else {
    r1 = pow(((r1 + 0.055)/1.055),2.4);
  }
    
  return r1;
}

double angleFormula (Colors color1, Colors color2, double x, double y) {
  double ux = color1.colorX - x;
  double uy = color1.colorY - y;
  double vx = color2.colorX - x;
  double vy = color2.colorY - y;

  double cross = ux * vy - uy * vx;
  double dot = ux * vx + uy * vy;
  double angle = atan2(abs(cross), abs(dot));
  return angle*180/π;
}

double lightCompare (double light1, double light2) {
  double compare = abs(light1 - light2);
  return compare;
}

double lightCheck (double r, double g, double b) {
  double red = r;
  double green = g;
  double blue = b;
  double lightLevel = 0.2126 * red + 0.7152 * green + 0.0722 * blue;
  return lightLevel;
}

void goodMatch (Colors color1, Colors color2) {
  ofstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "This file is recieving data";
  resultFile.close();
  
  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " work together very well. They have a high";
  cout << " level of contrast that would make them easy to see!" << endl << endl;
  cout << "Your colors work well together. They can be safely used with little fear that they will be mistaken as the same";
  cout << " color by someone colorblind." << endl << endl;
  // resultFile << "Color " << color1.colorNumber << " & Color " << color2.colorNumber << " work well togther." << endl << endl;
}

void midMatch (Colors color1, Colors color2) {
  fstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "This file is recieving data mid";
  resultFile.close();

  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " can work together. They contrast,";
  cout << " but are still similar. Use with care." << endl << endl;
  cout << "Your colors work somewhat well togther.";
  cout << " Your colors can be used together, but be careful. There is some contrast, but they are starting to look similar." << endl;
  cout << " In a larger palette, they are fine - especially when not used next to each other. Be careful about using them in" << endl;
  cout << " smaller palettes or placing them near each other though." << endl << endl;
}

void badMatch (Colors color1, Colors color2) {
  ofstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "This file is recieving data bad";
  resultFile.close();

  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " should not be used together. They";
  cout << " look very simlilar or near identitcal." << endl << endl;
  cout << "These colors do not work togther.";
  cout << "They should not be used in conjunction with one another. There is little to no contrast, and" << endl;
  cout << " someone with colorblindness would struggle to tell these two colors apart. Consider replacing one of" << endl;
  cout << " these colors with another. The colorblindness types definitions at the start of this program contain" << endl;
  cout << " color combinations to be wary of. It may be a place to start looking for alternatives." << endl << endl;
  resultFile << "Full sentence worth of words will it print let's see" << endl;
}

void comparison (Colors color1, Colors color2, Colors color3,char type) {
  double compare1;
  double compare2;
  double compare3;

  if (type == 'A' || type == 'a') { //Protan
    compare1 = angleFormula (color1, color2, 0.747, 0.253);
    compare2 = angleFormula (color1, color3, 0.747, 0.253);
    compare3 = angleFormula (color2, color3, 0.747, 0.253);
  }
  else if (type == 'B' || type == 'b') { //Deutan
    compare1 = angleFormula (color1, color2, 1.080, 0.800);
    compare2 = angleFormula (color1, color3, 1.080, 0.800);
    compare3 = angleFormula (color2, color3, 1.080, 0.800);
  }
  else { //Tritan
    compare1 = angleFormula (color1, color2, 0.171, 0.000);
    compare2 = angleFormula (color1, color3, 0.171, 0.000);
    compare3 = angleFormula (color2, color3, 0.171, 0.000);
  }

  double luminance = lightCheck (color1.getRed(), color1.getGreen(), color1.getBlue());
  double luminance2 = lightCheck (color2.getRed(), color2.getGreen(), color2.getBlue());
  double luminance3 = lightCheck (color3.getRed(), color3.getGreen(), color3.getBlue());

  double lightCompare1 = lightCompare (luminance, luminance2);
  double lightCompare2 = lightCompare (luminance, luminance3);
  double lightCompare3 = lightCompare (luminance2, luminance3);

  cout << endl << endl << "Your results are..." << endl << endl;

  fstream resultFile("Results.txt", ios::app);

  resultFile << "Color 1: " << endl << "Red: " << color1.userRed << endl << "Green: " << color1.userGreen << endl << "Blue: " << color1.userBlue << endl << endl;
  resultFile << "Color 2: " << endl << "Red: " << color2.userRed << endl << "Green: " << color2.userGreen << endl << "Blue: " << color3.userBlue << endl << endl;
  resultFile << "Color 3: " << endl << "Red: " << color3.userRed << endl << "Green: " << color3.userGreen << endl << "Blue: " << color3.userBlue << endl;
  resultFile << endl << endl;
  resultFile.close();
  
  if (compare1 >= 10 && compare2 >= 10 && compare3 >= 10 && lightCompare1 > 1 && lightCompare2 > 1 && lightCompare3 > 1) {
    cout << "All three of your colors work great together! Feel free to change absolutely nothing!" << endl;
    resultFile << "All three of your colors work great together! Feel free to change absolutely nothing!" << endl;
  }

  if (compare1 <= 10 && lightCompare1 < 1) {
    if (compare1 <= 1 && lightCompare1 < 0.25) {
      badMatch (color1,color2);
    }
  else {
    midMatch (color1,color2);
  }
  }
  else {
    goodMatch (color1, color2);
  }


if (compare2 <= 10 && lightCompare2 < 1) {
  if (compare2 <=1 && lightCompare2 < 0.25) {
    badMatch (color1,color3);
  }
  else {
    midMatch (color1,color3);
  }
}
else {
  goodMatch (color1, color3);
}


if (compare3 <= 10 && lightCompare3 < 1) {
  if (compare3 <=1 && lightCompare3 < 0.25) {
    badMatch (color2,color3);
  }
  else {
    midMatch (color2,color3);
  }
}

else {
  goodMatch (color2, color3);
}
cout << endl;

resultFile.close();

}