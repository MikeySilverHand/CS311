/******************************************
Template prepared by Kazumi Slott
CS311

Description of this program: ???????????????????

Your name: Michael Hernandez
Your programmer number: 16
Number of hours you spent: 3
Any difficulties?: Just troubles in understanding the instructions
*******************************************/
//What do you need to include? HINT: What are you using in main()?
//include your matrix.h
#include <iostream>
#include <fstream>
#include "matrix.h"
using namespace std;

int main()
{
  Matrix<double> m1(4,4);//info
  Matrix<double> m2(4,3);//func
  //Your matrices need to be of the same data type.  When you do multiplication, the data types of the 2 matrices need to be the same.

  //Create 2 input files yourself. You need to name them house_info.in and house_func.in, otherwise my auto-grader will not run your program.

  //Check matrixClient.cpp to see an example
  ifstream fin;
  //open the first file (which file should be the first? You need to figure it out.)
  fin.open("house_info.in");
  //load the data into the first matrix
  fin >> m1;
  //close fin
  fin.close();

  //open the second file
  fin.open("house_func.in");
  //load the data into the second matrix
  fin >> m2;
  //close fin
  fin.close();

  //use try and catch
  //In catch, show the following message.
  //cout << "SIZE ERROR" << endl;

  try
    {
      Matrix<double> r = m1 * m2;
      cout << r << endl;
    }
  catch(Matrix<double>::size_error)
    {
      cout << "SIZE ERROR" << endl;
    }

  return 0;
}
