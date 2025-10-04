/**************************************
Template created by Kazumi Slott
CS311

Your name:
Your programmer number:
Hours spent:
Any difficulties?:
**************************************/

#include <iostream>
using namespace std;

void swap(int& data1, int& data2)
{
  int temp = data1;
  data1 = data2;
  data2 = temp;
}

void print(const int ar[], int n)
{
  for(int i = 0; i < n; i++)
    cout << ar[i] << " ";
}


//https://www.youtube.com/watch?v=ROalU379l3U
//Implement the insertion sort by watching the above youTube video. Your algorithm has to match their dance.
void insertionSort(int ar[], int n)
{
  int before;
  
  for(int start = 1; start < n; start++)//keep going until we reach all numbers
    {
      int key = ar[start];//current element to be inserted
      before = start - 1;//get one before start 
      
      while(key < ar[before] && before >= 0)//if it is less than previous than switch until it hits beginning or a number smaller/same
	{
	  swap(ar[before + 1], ar[before]);
	  before--;
	}
    }
  //call swap
}


//The following function sorts the array in ascending order by moving the largest value to the end.
//Change the code so the array gets sorted in ascending order by moving the smallest value to the beginning.
//Make sure you change varibale names and comments to suit your new code.
//<REQUIREMENT> don't change the structure.
//You can find more information in my homework document
void selectionSort(int array[], int N)
{
  int smlIndx; //the index of the smallest value

  //first is the first index in unsorted part
  for(int first = 0; first < N; first++)
    {
      smlIndx = first; //assume the first item is the smallest
      //find the smallest in unsorted part ([first..N-1])
      for(int i = first; i < N; i++)
	{
	  if(array[i] < array[smlIndx]) //The current item is smaller
	    smlIndx = i;
	}

      //swap the smallest with the first item in the unsorted part
      swap(array[smlIndx],array[first]);
    }
}


//Replace the ????s.
//For more info on bubble sort, read my CS211 lec notes "Lec notes 2-2: bubble sort"
//You could also watch my CS211 lecture recording "Lecture 2/5(Fri) - bubble sort and enum" 
void bubbleSort(int ar[], int s)
{
  bool swapped = true; //true if there was swapping in the current iteration, false otherwise                                   
  int last = s-1; //last is the index of the left element of the last pair to be checked in the current iteration.

  while(swapped) //swapping required in the previous iteration or the first iteration starts. 
              //Also ubble sort requires up to N-1 iterations.     
    {
      swapped = false; //no swapping has happened yet when a new iteration starts.                               

      for(int i = 0; i <= last; i++) //check each adjacent pair of items in the unsorted part                    
        {
	  if(ar[i] > ar[i+1]) //the pair is out of order                                                          
	    {
	      swap(ar[i], ar[i+1]);
	      swapped = true; //swapping required - meaning we need to proceed to the next iteration.            
	    }
        }
      last--; //the area to be checked shrinks down after each iteration                                     
    }//end of while                                                                                              
}


int partition(int ar[], int start, int end)
{
  //copy and paste partition() from your quickSort.cpp
  //I have 3 variables: pivot, i and swap_index. You may have any local variables.
  int pivot, i, swap_index;
  
  //swap the middle element with the last element first (recall this would be a good idea in case the list is sor \
  ted already).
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
  //copy and paste quickSort() from your quickSort.cpp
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

void merge(int ar[], int first, int last)
{
  //copy and paste merge() from your mergeSort.cpp
  //For implementation of this function, refer to my lecture notes "merge sort"
  //If you used a different technique, you would receive zero points.
  int left, mid, right, i = 0;
  
  left = first;
  mid = (first + last)/2;
  right = mid + 1;
  
  int s = last - first + 1;
  int* temp = new int[s];
  
  //Also make sure you are making a stable sorting algorithm.
  while(left <= mid && right <= last)//if either left is over mid or right over last
    {
      if(ar[left] > ar[right])//right is less than or equal then copy over to temp
        temp[i++] = ar[right++];
      else //less is less than then copy over to temp
        temp[i++] = ar[left++];
    }
  
  //put the rest of the numbers in the temp
  while(left <= mid)
    temp[i++] = ar[left++];
  while(right <= last)
    temp[i++] = ar[right++];
  
  //copys over temp to the array
  for(i = 0; i < s; i++, first++)
    ar[first] = temp[i];
  
  //Don't forget to destroy temp array, which is created dynamically
  delete[] temp;
  
}

void mergeSort(int ar[], int first, int last)
{
  //copy and paste mergeSort()from your mergeSort.cpp
  //For implementation of this function, refer to my lecture notes "merge sort"
  //if it is less than 1 element
  if(last <= first)
    return;
  
  int middle = (first + last)/2;
  
  mergeSort(ar, first, middle);//left side of array
  mergeSort(ar, middle + 1, last);//right side of array
  merge(ar, first, last);//the whole array
}


