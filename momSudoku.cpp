/***************************************************
Template implemented by Kazumi Slott
CS311

Sudoku - application of backtracking
This program will show all the possible answers to a sudoku problem.

Your name: Michael
Your programmer number: 16
Hours spent: 0.25
Any difficulties?: Understanding directions
Complexity of this algorithm: O(SIZE^n) using SIZE and n (the total number of zeros)
***************************************************/
#include <iostream>
#include <cmath> //for sqrt()
using namespace std;

const int SIZE = 9;
bool valid(int s[][SIZE], int y, int x, int num);
void printSudoku(const int s[][SIZE]);
void solve(int s[][SIZE]);

int main()
{
            // Y    X  
            //ROW COLUMN
  int sudoku[SIZE][SIZE] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
			    {6, 0, 0, 1, 9, 5, 0, 0, 0}, 
			    {0, 9, 8, 0, 0, 0, 0, 6, 0},
			    {8, 0, 0, 0, 6, 0, 0, 0, 3},
			    {4, 0, 0, 8, 0, 3, 0, 0, 1},
			    {7, 0, 0, 0, 2, 0, 0, 0, 6},
			    {0, 6, 0, 0, 0, 0, 2, 8, 0},
			    {0, 0, 0, 4, 1, 9, 0, 0, 5},
			    //{0, 0, 0, 0, 8, 0, 0, 7, 9}}; //one solution
			    {0, 0, 0, 0, 8, 0, 0, 0, 0}}; //two solutions
  
  int row, column, number;
  string answer;
  char ch;

  cout << "/////////////////////////////////////////////////////////////////////////////////////////////" << endl;
  cout << "Welcome to Mom Sudoku. This is a 9 by 9 matrix so please guess only with numbers between 1-9." << endl;
  cout << "/////////////////////////////////////////////////////////////////////////////////////////////" <<	endl;
  cin.get(ch);
  
  do
    {
      printSudoku(sudoku);
      cout << "Which row and column would you like to change?" << endl;
      cout << "Row: ";
      cin >> row;
      cout << "Column: ";
      cin >> column;
      cout << "Number: ";
      cin >> number;
      if(valid(sudoku, row-1, column-1, number))
	cout << "This will work. :)" << endl;
      else
	cout << "This will not work. :)" << endl;

      cout << "Would you like to contiue? Yes or No. ";
      cin >> answer;

    }while(answer != "n" || answer != "N" || answer != "no" || answer != "No");

  printSudoku(sudoku);
  cin.get(ch);
  
  cout << "Thank you for playing!" << endl;
  
  return 0;
}


//This function will tell if num is possible at y(row), x(column)
bool valid(int s[][SIZE], int y, int x, int num)
{
  //checks to see if num exists in this row (y)
  for(int i = 0; i < SIZE; i++) 
    if(s[y][i] == num) //num exists
      return false;

  //checks to see if num exists in this column (x)
  for(int i = 0; i < SIZE; i++)
    if(s[i][x] == num) //num exists
      return false;

  //check to see if num exists within the box
  int box_size = (int)sqrt(SIZE);
  int y0 = (y/box_size)*box_size;//y0 is the index of the top boundary of the box
  int x0 = (x/box_size)*box_size;//x0 is the index of the left boudary of the box
  for(int r = 0; r < box_size; r++)
    for(int c = 0; c < box_size; c++)
      if(s[y0+r][x0+c] == num)
	return false;

  //num wasn't found in the same row, colum or box
  s[y][x] = num;
  return true;
}

/*
//solve sudoku using a backtracking technique
void solve(int s[][SIZE])
{

//***************************************************************************************
//***************************************************************************************
//Make sure you state the complexity of this algorithm at the top where you put your name.
//***************************************************************************************
//***************************************************************************************

  for(int row = 0; row < SIZE; row++)//for each row
    for(int col = 0; col < SIZE; col++)//go through each column
      {
	if(s[row][col] == 0)//If the current slot is 0, look for a number that works
	  {
	    for(int i = 1; i <= SIZE; i++) //a number can be 1 through SIZE
	      {
		if(valid(s, row, col, i)) //call valid to see if the current number is possible
		  {
		    s[row][col] = i; //possible, then put the current number into the current slot.
		    solve(s); //call solve() recursively
		    s[row][col] = 0;//backtracked. it was a bad choice. Place 0 back in there. Try the next number.
		  }
	      }

	    //tried out num = 1 through SIZE, but none worked
	    return; //there is no possible answer for the current slot. needs to backtrack (going back to the caller). 
	  }//end of if 0
      }//end of for(each column)

  printSudoku(s); //There are no more zeros. A solution was found. Print each possible answer.
  char ch;	    
  cin.get(ch); //read in <enter>

}
*/


void printSudoku(const int s[][SIZE])
{
  int rSum = 0, cSum = 1;
  cout << "  1 2 3  4 5 6  7 8 9" << endl;
  for(int r = 0; r < SIZE; r++, rSum++)
    {
      if(rSum % 3 == 0)
	cout << "----------------------" << endl;
      
      cout << r + 1; 
      cout << "|";
      for(int c = 0; c < SIZE; c++, cSum++)
	{
	  cout << s[r][c] << " ";
	  
	  if(cSum % 3 == 0)
	    cout << "|";
	}
      cout << endl;
    }
  cout << endl;
}
