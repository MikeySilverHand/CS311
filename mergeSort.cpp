/**********************************
Templated created by Kazumi Slott
CS311

Your name: Michael Hernandez
Your programmer number: 16
Hours spent: 2
Any difficulties?: understanding directions
***********************************/
#include <iostream>
using namespace std;

void printAr(const int ar[], int s)
{
 for(int i = 0; i < s; i++)
    cout << ar[i] << " ";
  cout << endl;
}

void merge(int ar[], int first, int last)
{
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
  //For implementation of this function, refer to my lecture notes "merge sort"
  //if it is less than 1 element
  if(last <= first)
    return;

  int middle = (first + last)/2;
  
  mergeSort(ar, first, middle);//left side of array
  mergeSort(ar, middle + 1, last);//right side of array
  merge(ar, first, last);//the whole array
}

int main()
{
  int ar[] = {1, 8, 6, 4, 10, 5, 3, 2, 22}; //the array used in my lecture notes
  mergeSort(ar, 0, 8);
  printAr(ar, 9); //1 2 3 4 5 6 8 10 22

  int ar1[] = {1, 7, 5, 3, 9, 4};
  mergeSort(ar1, 0, 5);
  printAr(ar1, 6); //1 3 4 5 7 9 

  int ar2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  mergeSort(ar2, 0, 9);
  printAr(ar2, 10); //1 2 3 4 5 6 7 8 9 10

  return 0;
}
