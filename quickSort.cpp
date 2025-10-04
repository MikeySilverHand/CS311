/**********************************
Templated created by Kazumi Slott
CS311

Your name: Michael Hernandez
Your programmer number: 16
Hours spent: 2
Any difficulties?: Understanding directions
***********************************/
#include <iostream>
#include "swap.h" //include your swap.h for mySwap().  If you didn't make it for our first homework or it didn't work, you could implement it down below within this program.
using namespace std;

void printAr(const int ar[], int s)
{
 for(int i = 0; i < s; i++)
    cout << ar[i] << " ";
  cout << endl;
}

int partition(int ar[], int start, int end)
{
  //I have 3 variables: pivot, i and swap_index. You may have any local variables.
  int pivot, i, swap_index;
  
  //swap the middle element with the last element first (recall this would be a good idea in case the list is sorted already).
  i = (start+end)/2;
  swap(ar[i], ar[end]);
  
  //For implementation of this function, refer to my lecture notes "quick sort". 
  //If you used a different way, you would receive zero points.
  pivot = ar[end];//set it to the pivot number
  swap_index = start;// make the swap_index start at the beginning
  
  for(i = start; i < end; i++)
    {
      if(ar[i] < pivot)//if it is smaller than switch red with green
	{
	  swap(ar[i], ar[swap_index]);
	  swap_index++;
	}
    }

  swap(ar[swap_index], ar[end]); //move pivot to the end of the numbers that it is less than
  
  //This function returns the index where the pivot value went in.
  return swap_index;
}

void quickSort(int ar[], int start, int end)
{
  int part;
  
  if(start < end) //If the partition has only one element or none, return. 
                   //In other words, if the partition has at least 2 elements, go inside the if.
                   //use start and end to figure out how many elements you have in the partition.
    {
      //call partition.
      part = partition(ar, start, end);
      
      //quickSort on the left partition
      quickSort(ar, start, part-1);
      
      //quickSort on the right partition
      quickSort(ar, part+1, end);
    }
}

int main()
{
  int ar[] = {15, 10, 5, 7, 1, 4, 12, 8, 6};
  quickSort(ar, 0, 8);
  printAr(ar, 9); //1 4 5 6 7 8 10 12 15

  int ar1[] = {1, 7, 5, 3, 9, 4};
  quickSort(ar1, 0, 5);
  printAr(ar1, 6); //1 3 4 5 7 9 

  int ar2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  quickSort(ar2, 0, 9);
  printAr(ar2, 10); //1 2 3 4 5 6 7 8 9 10

  return 0;
}
