
# Nicki's CIE Colorblindness Palette Evaluator
## **Version 3.1**
Provided a palette of 3 colors and a choice
of 3 types of colorblindness, determines similarity
between the colors in relation to each other from the
persepctive of someone with the selected type of colorblindness
and offers an alternative (when applicable);

## New in v3.1:
- Many bug fixes and boundary checks
    - Color values now are bound with range
    - File names must exist before being opened (Failsafe)
- Added color replacement suggestions for select circumstances and color combinations
- Fixed typos and clarified instructions
- Reformatted for readability
- Changed color log to contain detailed feedback

## Developer

Nicole Rogers

## Example
There is an example file with some random numbers that can be used to test the batch testing feature. Additional files should be formatted similarly

## Example Input
1 1 1
1 1 1
1 1 1

255 255 255
255 255 255
255 255 256

132 19 128
32 39 10
56 209 81

23 56 89
132 255 1
90 34 300

90 47 64
61 54 165
35 234 78

## Example Output
Using the first color example,
here is an example of the program running:

```
Hello and welcome to the Color Blindness Palette Checker!

Just input one of the available types of color blindness and 3 colors
and find out if your colors are visible to someone with that type of vision.

Before we begin, would you like a brief definition of the 3 common types of color blindness
(y/n): n
All right, let's continue then.

Which of these types of colorblindness would you like to check for?
A. Protanopia or B. Deuteranopia or C.Tritanopia
(A/B/C): c

Moving on then, would you like to input one set of 3 colors or multiple?
A. One set   B. Many sets
(A/B): b
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *


For a color batch, please provide a .txt file matching the following setup.

Each color used should be in RGB format and will be compared in 3 color palettes.
Each section of the color (the R, G, and B) should be seperated by a space and
should be a number between 0-255Each color should be on a new line.

If unsure, there is a provided Example.txt file that can be filled out,
 modified, or used as a reference guide

Please upload your .txt file here (Example.txt)
File: Example.txt

* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *



Your results show that...

Color 1 & Color 2 are near identical and should not be used together.

Color 1 & Color 3 are near identical and should not be used together.

Color 2 & Color 3 are near identical and should not be used together.


* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *



Your results show that...

Color 1 & Color 2 are near identical and should not be used together.

Color 1 & Color 3 are near identical and should not be used together.

Color 2 & Color 3 are near identical and should not be used together.


*** WARNING ***
One of your values for this set is outside of the acceptable range. Your results
for this set cannot be guaranteed to be accurate. Please ensure all values
are between 0-255 and try again.

* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *



Your results show that...

Color 1 & Color 2 work together very well.

Color 1 & Color 3 work together very well.

Color 2 & Color 3 can work together,
but are begininng to be seen as similar.


* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *



Your results show that...

Color 1 & Color 2 can work together,
but are begininng to be seen as similar.

Color 1 & Color 3 work together very well.

Color 2 & Color 3 work together very well.


*** WARNING ***
One of your values for this set is outside of the acceptable range. Your results
for this set cannot be guaranteed to be accurate. Please ensure all values
are between 0-255 and try again.

* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *



Your results show that...

Color 1 & Color 2 work together very well.

Color 1 & Color 3 work together very well.

Color 2 & Color 3 can work together,
but are begininng to be seen as similar.


Please reference the Results.txt file for a log of tested colors as well as
additional information and suggestions for your results.
==================================================================================================

Thank you for using the Color Blindness Palette Checker!
```
