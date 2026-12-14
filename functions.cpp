#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>
#include "colors.h"
using namespace std;

double π = 3.14159265358979323846;

void intro () {
  char wantDefinition;
  cout << "Hello and welcome to the Color Blindness Palette Checker!\n\n";
  cout << "Just input one of the available types of color blindness and 3 colors" << endl;
  cout << "and find out if your colors are visible to someone with that type of vision.\n\n";
  
  do {
    cout << "Before we begin, would you like a brief definition of the 3 common types of color blindness" << endl;
    cout << "(y/n): ";
    cin >> wantDefinition;

    if (wantDefinition == 'y' || wantDefinition == 'Y') {
      cout << "All right," << endl;
      cout << "-----------------------------------------------------------------------------------------------\n";
      cout << "Protanopia and Deuteranopia are both known as forms of Red/Green color blindness." << endl << "People with ";
      cout << "these two types of color blindness struggle to differentiate between " << endl;
      cout << "reds, greens, browns, and oranges." << endl << endl;
      cout << "Tritanopia is also known as blue/yellow color blindness. People with" << endl;
      cout << "this kind of color blindness struggle to differentiate between blue," << endl;
      cout << "yellow, violet, red, blue, and green." << endl;
      cout << "_______________________________________________________________________________________________\n\n";
    }

    else if (wantDefinition == 'n' || wantDefinition == 'N') {
      cout << "All right, let's continue then.\n\n";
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

  do {
  cout << "Color " << i << ":" << endl;
  cout << "   Red:";
  cin >> red;

  cout << "   Green:";
  cin >> green;

  cout << "   Blue:";
  cin >> blue;

  if ((red < 0 || red > 255) || (green < 0 || green > 255) || (blue < 0 || blue > 255)) {
    cout << "One of your inputs is outside of the allowed range. Please\n";
    cout << "check your values and try again.\n\n";
  }
  } while ((red < 0 || red > 255) || (green < 0 || green > 255) || (blue < 0 || blue > 255));

  Colors color1(i,red,green,blue);

  return color1;
}

string batchFileGather () {
  string userFile;
  cout << "\nFor a color batch, please provide a .txt file matching the following setup.\n\n";
  cout << "Each color used should be in RGB format and will be compared in 3 color palettes.\nEach section";
  cout << " of the color (the R, G, and B) should be seperated by a space and\nshould be a number between 0-255";
  cout << "Each color should be on a new line.\n\n";
  cout << "If unsure, there is a provided Example.txt file that can be filled out,\n modified, or used as a reference guide\n\n";

  cout << "Please upload your .txt file here (Example.txt)\nFile: ";
  cin >> userFile;
  cout << endl;

  return userFile;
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

double angleFormula (Colors color1, Colors color2, double* copunctalCoordinates) {
  double ux = color1.colorX - copunctalCoordinates[0];
  double uy = color1.colorY - copunctalCoordinates[1];
  double vx = color2.colorX - copunctalCoordinates[0];
  double vy = color2.colorY - copunctalCoordinates[1];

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



string determineColor (Colors color) {
  string assignedColor;
  if (color.colorX >= 0.0 && color.colorX <= 0.35) {
    if (color.colorY >= 0.0 && color.colorY <= 0.35) {
      if (color.colorX >= 0.0 && color.colorX <= 0.2) {
        assignedColor = "blue";
      }
      else {
        assignedColor = "purple";
      }
    }
    else if (color.colorY >= 0.36 && color.colorY <= 0.5){
      assignedColor = "teal";
    }
    else {
      assignedColor = "green";
    }
  }

  if (color.colorX >= 0.36 && color.colorX <= 0.6) {
    if (color.colorY >= 0.05 && color.colorY <= 0.3) {
      assignedColor = "pink";
    }
    else if (color.colorX >= 0.36 && color.colorX <= 0.46){
      assignedColor = "yellow";
    }
    else {
      assignedColor = "orange";
    }
  }

  if (color.colorX >= 0.61 && color.colorX <= 0.75) {
    assignedColor = "red";
  }
  return assignedColor;
}

void colorSuggest (string color1, string color2, char type) {
  ofstream suggestion;
  suggestion.open("Results.txt", ios::app);

  if (type == 'a' || type == 'A' || type == 'b' || type == 'B') {
    if ((color1 == "red" || color1 == "green") && (color2 == "red" || color2 == "green")) {
      suggestion << "Consider increasing the brightness of one of thse colors, or replacing it with a blue\n";
      suggestion << "or a magenta for a more visible color palette\n\n";
    }
  }

    if (type == 'c' || type == 'C') {
    if ((color1 == "blue" || color1 == "green") && (color2 == "blue" || color2 == "green")) {
      suggestion << "Consider replacing one of these colors with anothor cool color. Perhaps\n";
      suggestion << "a yellow or a purple may work.\n\n";
    }
  }

      if (type == 'c' || type == 'C') {
    if ((color1 == "yellow" || color1 == "purple") && (color2 == "blue" || color2 == "green")) {
      suggestion << "Consider replacing one of these colors with a red, orange, or green.\n\n";
    }
  }

  suggestion.close();
}



void goodMatch (Colors color1, Colors color2) {
  ofstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "Color " << color1.getID() << " and Color " << color2.getID() << "- " << endl;
  resultFile << "These colors work very well together and provide a high level of contrast." << endl;
  resultFile << "There is little to no risk of them being viewed as the same, so feel free to use these colors" << endl;
  resultFile << "anywhere!" << endl << endl;
  resultFile.close();
  
  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " work together very well." << endl << endl;
}

void midMatch (Colors color1, Colors color2) {
  ofstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "Color " << color1.getID() << " and Color " << color2.getID() << "- " << endl;
  resultFile << "These colors are usable together, but are beginning to look similar." << endl;
  resultFile << "In a larger palette or when used far from each other, these colors are fine. Be wary" << endl;
  resultFile << "of using them side by side or in isolation." << endl << endl;
  resultFile.close();

  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " can work together," << endl;
  cout << "but are begininng to be seen as similar." << endl << endl;
}

void badMatch (Colors color1, Colors color2) {
  ofstream resultFile;
  resultFile.open("Results.txt", ios::app);
  resultFile << "Color " << color1.getID() << " and Color " << color2.getID() << "- " << endl;
  resultFile << "These colors do not work together at all. They show almost no contrast or differences." << endl;
  resultFile << "To someone with colorblindness, these colors would appear identical. Do not use these colors" << endl;
  resultFile << "in a shared palette." << endl << endl;
  resultFile.close();

  cout << "Color " << color1.getID() << " & Color " << color2.getID() << " are near identical and should not be used together." << endl << endl;
}

void comparison (Colors color1, Colors color2, Colors color3,char type) {
  double compare1;
  double compare2;
  double compare3;

  string assignedColor1 = determineColor (color1);
  string assignedColor2 = determineColor (color2);
  string assignedColor3 = determineColor (color3);

  cout << "* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *\n\n";

  if (type == 'A' || type == 'a') { //Protan
    double copunctalCoordinates[2] = {0.747, 0.253};
    compare1 = angleFormula (color1, color2, copunctalCoordinates);
    compare2 = angleFormula (color1, color3, copunctalCoordinates);
    compare3 = angleFormula (color2, color3, copunctalCoordinates);
  }
  else if (type == 'B' || type == 'b') { //Deutan
    double copunctalCoordinates[2] = {1.080, 0.800};
    compare1 = angleFormula (color1, color2, copunctalCoordinates);
    compare2 = angleFormula (color1, color3, copunctalCoordinates);
    compare3 = angleFormula (color2, color3, copunctalCoordinates);
  }
  else { //Tritan
    double copunctalCoordinates[2] = {0.171, 0.000};
    compare1 = angleFormula (color1, color2, copunctalCoordinates);
    compare2 = angleFormula (color1, color3, copunctalCoordinates);
    compare3 = angleFormula (color2, color3, copunctalCoordinates);
  }

  double luminance = lightCheck (color1.getRed(), color1.getGreen(), color1.getBlue());
  double luminance2 = lightCheck (color2.getRed(), color2.getGreen(), color2.getBlue());
  double luminance3 = lightCheck (color3.getRed(), color3.getGreen(), color3.getBlue());

  double lightCompare1 = lightCompare (luminance, luminance2);
  double lightCompare2 = lightCompare (luminance, luminance3);
  double lightCompare3 = lightCompare (luminance2, luminance3);

  cout << endl << endl << "Your results show that..." << endl << endl;

  fstream resultFile("Results.txt", ios::app);


  resultFile << "=============================================================================================================\n\n";
  resultFile << "Welcome to the Results Page. This is a log of recent uses";
  resultFile << " and some additional information about your results." << endl << endl; 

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
      colorSuggest (assignedColor1, assignedColor2, type);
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
    colorSuggest (assignedColor1, assignedColor3, type);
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
    colorSuggest (assignedColor2, assignedColor3, type);
  }
  else {
    midMatch (color2,color3);
  }
}

else {
  goodMatch (color2, color3);
}

cout << endl;

}