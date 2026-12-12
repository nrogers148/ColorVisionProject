//Author: Nicole Rogers
#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <string>
#include "colors.h"
#include "functions.h"

using namespace std;

//after getting color blindness types, alter a variable to match the types calculation decimals and then pass those to the function

int main () {
  Colors userColor1;
  Colors userColor2;
  Colors userColor3;
  Colors batchColor;
  Colors batchColor2;
  Colors batchColor3;
  string userFile;
  char blindType;
  char batchTestQuestion;
  int count = 0;

  intro('y');

  cout << "Now, which type of colorblindness would you like to check for?" << endl;
  cout << "A. Protanopia or B. Deuteranopia or C.Tritanopia" << endl;
  cout << "(A/B/C): " << endl;
  cin >> blindType;

  while (blindType != 'A' && blindType != 'B' && blindType != 'C') {
    cout << "Invalid entry. Please enter A, B, or C" << endl;
    cin >> blindType;
  }

  //Color Gathering
  cout << "Moving on then, would you like to input one set of 3 colors or multiple?" << endl;
  cout << "A. One set   B. Many sets" << endl;
  cout << "(A/B): " << endl;
  cin >> batchTestQuestion;

  if (batchTestQuestion == 'a' || batchTestQuestion == 'A') {
    cout << "Please input 3 colors in RGB format on the lines below." << endl;
    Colors color1 = colorGather(count);
    Colors color2 = colorGather(count);
    Colors color3 = colorGather(count);
    comparison (color1,color2,color3, blindType);
  }

  else if (batchTestQuestion == 'b' || batchTestQuestion == 'B') {
    cout << "For a color batch, please have 3 colors in RGB format per set." << endl;
    cout << "Each section of the color (R, G, and B) should be separated by a space or a new line." << endl;
    cout << endl << "Please upload a .txt file or fill in the provided template. (Example.txt)" << endl;
    cin >> userFile;
    fstream inputFile(userFile, ios::in);
    ofstream resultSetUp ("Results.txt", ios::out);
    resultSetUp << "Welcome to the Results Page. Here is a log of recent uses";
    resultSetUp << " and some additional information about your results." << endl; 
    resultSetUp.close();
    
    while (!inputFile.eof()) {
      double r;
      double g;
      double b;
      count++;

      inputFile >> r >> g >> b;
      batchColor = Colors(count,r,g,b);
      inputFile >> r >> g >> b;
      batchColor2 = Colors(count,r,g,b);
      inputFile >> r >> g >> b;
      batchColor3 = Colors(count,r,g,b);
      comparison (batchColor, batchColor2, batchColor3, blindType);
    }
  }

  else {
    cout << "Invalid entry. Please enter A or B" << endl;
  }

  cout << "Thank you!" << endl << endl;

  cout << "For a backup of the colors you used, please look at the 'Results' file." << endl;
  cout << "Thank you for using the Color Blindness Palatte Checker!" << endl;

  }