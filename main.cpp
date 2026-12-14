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

  intro();

  cout << "Which of these types of colorblindness would you like to check for?" << endl;
  cout << "A. Protanopia or B. Deuteranopia or C.Tritanopia" << endl;
  cout << "(A/B/C): ";
  cin >> blindType;
  cout << endl;

  while (blindType != 'A' && blindType != 'B' && blindType != 'C' && blindType != 'a' && blindType != 'b' && blindType != 'c' ) {
    cout << "Invalid entry. Please enter A, B, or C" << endl;
    cin >> blindType;
  }

  //Color Gathering
  cout << "Moving on then, would you like to input one set of 3 colors or multiple?" << endl;
  cout << "A. One set   B. Many sets" << endl;
  cout << "(A/B): ";
  cin >> batchTestQuestion;

  cout << "* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *\n\n";

  if (batchTestQuestion == 'a' || batchTestQuestion == 'A') {
    cout << "Please input 3 colors in RGB format on the lines below." << endl;
    Colors color1 = colorGather(count);
    Colors color2 = colorGather(count);
    Colors color3 = colorGather(count);
    comparison (color1,color2,color3, blindType);
  }

  else if (batchTestQuestion == 'b' || batchTestQuestion == 'B') {
    userFile = batchFileGather();
    ifstream inputFile;

    inputFile.open(userFile, ios::in);
    ofstream resultSetUp ("Results.txt", ios::out);

    while (!inputFile.is_open() || userFile == "Results.txt") {
      inputFile.close();

      cout << "That file cannot be found or is invalid. Please check your entry and try again.\n";
      cout << "Please upload your .txt file here (Example.txt)\nFile: ";
      cin >> userFile;
      cout << endl;
      inputFile.open(userFile, ios::in);

    }

    while (!inputFile.eof()) {
      double r;
      double g;
      double b;
      count = 1;

        inputFile >> r >> g >> b;
        batchColor = Colors(count,r,g,b);
        inputFile >> r >> g >> b;
        count++;
        batchColor2 = Colors(count,r,g,b);
        inputFile >> r >> g >> b;
        count++;
        batchColor3 = Colors(count,r,g,b);
        comparison (batchColor, batchColor2, batchColor3, blindType);

        if ((r < 0 || r > 255) || (g < 0 || g > 255) || (b < 0 || b > 255)) {
          cout << "*** WARNING ***\n";
          cout << "One of your values for this set is outside of the acceptable range. Your results\n";
          cout << "for this set cannot be guaranteed to be accurate. Please ensure all values\n";
          cout << "are between 0-255 and try again.\n\n";
        }
    }
  }

  else {
    cout << "Invalid entry. Please enter A or B" << endl;
  }

  cout << "Please reference the Results.txt file for a log of tested colors as well as\n";
  cout << "additional information and suggestions for your results." << endl;
  cout << "==================================================================================================\n\n";
  cout << "Thank you for using the Color Blindness Palette Checker!" << endl;

  }