/******************************************************************************                                           
Template prepared by Kazumi Slott                                                  
CS311                                                                              
This program sorts an array of persons using a stable sorting algorithm.
You will also see what happens if you do the same using an unstable sorting algorithm.                                            
                                                                                   
Your name: Michael Hernandez
Your programmer number: 16                                                      
Hours spent: 3                                                         
Any difficulties?: Understanding instructions
*******************************************************************************/
#include <iostream>
#include <fstream>
#include <iomanip>
#include "swap.h" //<=== include your swap.h if you made it so you can call your mySwap() in stableSort(). 
                      //     If you didn't make it, you can make a swap function in this file or call the library's swap(). 
using namespace std;

const int SIZE = 13;

struct person
{
  string fN;
  string lN;
  int grade;
};

bool fillAr(person a[])
{
  ifstream fin;
  fin.open("/cs/slott/cs311/stableSort3.in");

  if(!fin)
    {
      cout << "You don't have the input file" << endl;
      return false;
    }
  string f, l;
  int g;
  int i = 0;

  fin >> f >> l >> g;
  while(fin)
    {
      a[i].fN = f;
      a[i].lN = l;
      a[i++].grade = g;
      fin >> f >> l >> g;
    }
  fin.close();
  return true;
}

void printAr(const person a[])
{
  for(int i = 0; i < SIZE; i++)
    cout << a[i].grade << "  " << left << setw(10) << a[i].lN << setw(10) << a[i].fN << endl;
}

//You need to create some functions here, which will be called from stableSort()
bool grade(person p1, person p2)
{
  return p1.grade <= p2.grade;
}

bool lastName(person p1, person p2)
{
  return p1.lN <= p2.lN;
}

bool firstName(person p1, person p2)
{
  return p1.fN <= p2.fN;
}

void bubbleSort(person ar[], int s, bool (&func)(person, person))
{
  bool swapped = true; //true if there was swapping in the current iteration, false otherwise
  int last = s-1; //last is the index of the left element of the last pair to be checked in the current iteration.

  while(swapped) //swapping required in the previous iteration or the first iteration starts.
              //Also ubble sort requires up to N-1 iterations.
    {
      swapped = false; //no swapping has happened yet when a new iteration starts.

      for(int i = 0; i < last; i++) //check each adjacent pair of items in the unsorted part
        {
          if(!func(ar[i], ar[i+1])) //the pair is out of order
            {
              swap(ar[i], ar[i+1]);
              swapped = true; //swapping required - meaning we need to proceed to the next iteration.
            }
        }
      last--; //the area to be checked shrinks down after each iteration
    }//end of while
}

void selectionSort(person array[], int N, bool (&func)(person, person))
{
  int lrgIndx; //the index of the largest value

  //last is the last index in unsorted part
  for(int last = N-1; last >= 1; last--)
    {
      lrgIndx = 0; //assume the first item is the largest
      //find the largest in unsorted part ([0..last])
      for(int i = 1; i <= last; i++)
        {
          if(!func(array[i], array[lrgIndx])) //The current item is larger
            lrgIndx = i;
        }

      //swap the largest with the last item in the unsorted part
      swap(array[lrgIndx],array[last]);
    }
}

int main()
{
  person ar[SIZE];
  
  cout << "+++++ stable sorting algo +++++" << endl;
  if(fillAr(ar))
    {
      cout << "--- original ---" << endl;
      printAr(ar);

      //You need to sort the array here using the stable sorting algorithm
      //HINT: call stableSort multiple times.
      bubbleSort(ar, SIZE, firstName);
      bubbleSort(ar, SIZE, lastName);
      bubbleSort(ar, SIZE, grade);

      cout << "--- result ---" << endl;
      printAr(ar);
    }

  cout << "\n+++++ unstable sorting algo +++++" << endl;
  if(fillAr(ar))
    {
      cout << "--- original ---" << endl;
      printAr(ar);

      //Try the same as above using the unstable sorting algorithm to see what happens
      selectionSort(ar, SIZE, firstName);
      selectionSort(ar, SIZE, lastName);
      selectionSort(ar, SIZE, grade);
      
      cout << "--- result ---" << endl;
      printAr(ar);
    }

  return 0;
}


