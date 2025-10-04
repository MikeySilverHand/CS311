/*****************************************
Template written by Kazumi Slott
CS311

Your name: Michael Hernandez
Your programmer number: 16
Hours spent: 3
Any difficulties?: Understanding instructions
*******************************************/
#include <iostream>
#include <time.h>
#include <fstream>
#include <cstdlib>
#include "/cs/slott/cs211/checkInput.h"
using namespace std;

//print an integer array of size n
void print(int ar[], int n)
{
  //This function is completed for you. Don't change it.

  for(int i = 0; i < n; i++)
    cout << ar[i] << " ";
  cout << endl;
}

//called from max_heapify and heapSort
void exchange(int& a1, int& a2)
{
  //I have 3 lines of code here.
  int temp = a1;
  a1 = a2;
  a2 = temp;
}

//turns a heap rooted at i into a max-heap, assuming the left and right subtrees are already max-heaps.
//n is the number of elements in the heap
void max_heapify(int ar[], int n, int i)
{
  
  int l = 2*i +1; //the index of the left child of i
  int r = 2*i +2; //the index of the right child of i
  int largest = i; //the index of the largest value among the values at i, l and r

  //look for the largest among 3 elements at i, l and r. largest gets the index of the largest value.
  //Causion: Make sure l and r don't go over the heap's range. 
  //         l and r calculated may not exist in the heap.
  //         Check the validity of l or r before you use it (???? below).
  //              e.g  if(???? && a[l] > a[largest])

  //I have 4 lines of code here. You can have more or less.
  if(l < n && ar[l] > ar[largest])
    largest = l;

  if(r < n && ar[r] > ar[largest])
    largest = r;

  //The largest is either the right or left child. We need to exchange the parent with it.
  if(largest != i)
    {
      //exchange the 2 values
      //There might be a violation at the position that was exchanged. Call max_heapify to fix it.
      exchange(ar[i], ar[largest]);      
      max_heapify(ar, n, largest);
    }
}

//turns the entire array/tree into a max heap rooted at 0
//n is the number of elements we have in the array
void build_max_heap(int ar[], int n)
{
  //2 lines of code in this function

  for (int i = n/2 - 1; i >= 0; i--)
    max_heapify(ar, n, i); //turn the smallest subtrees into max-heaps and work your way up
  
}

//a is an unordered list to start with
//use max_heapify to sort a
//n is the number of elements in the array
void heapSort(int a[], int n)
{
  //I have 6 lines of code in this function. You can have more or less.

  //build max heap from an unordered list
  //call build_max_heap
  build_max_heap(a, n);
  
  int size = n; //size of the unsorted portion of the array

  while(size > 1) //repeat until heap has only 1 element
    {  
      //swap max element with last element - max element is now the last element
      exchange(a[size-1], a[0]);
      
      //discard the last element from the heap
      size--;
	
      //root may violate max-heap property, but children are max heaps. run max_heapify to fix it.
      max_heapify(a, size, 0);
    }
}

//this function corrects a violiation at i by bubbling it up to the correct place                             
//a is a heap                                                                                                
void bubbleUp(int a[], int i)
{
  //Write this function after you made insert() and while you are making remove().
  while(i > 0 && a[(i-1)/2] < a[i])
    {
      {
	exchange(a[i], a[(i-1)/2]);
	i = (i-1)/2;
      }
    }
}

//a is a max heap                                                                                            
//cap is the capacity of the heap                                                                            
//n is the number of elements the heap currently has before insertion                                        
//el is the new element to be inserted                                                                       
void insert(int a[], int cap, int& n, int el)
{
  //refer to lecture notes
  //throw "The array is full" if the array is full.
  //write this function without calling bubbleUp() first. When you work on remove(), you will notice you will
  //have to have the same code there. Move the code into bubbleUp() and call it to avoid redundancy.
  if(n == cap)
    throw "The array is full";

  a[n] = el;
  n++;

  bubbleUp(a, n-1);
}

//This function returns the index where key was found or throws an exception if key is not found.                                   
//a is a max heap.                                                                                 
//n is the number of elements in the heap.                                                                                
//key is the element we are looking for.                                                                                             
int find(const int a[], int n, int key)
{
  //This function is completed for you. Don't change it.

  for(int i = 0; i < n; i++)                                                                                            
    if(a[i] == key)
      return i;

  throw "The element doesn't exist";
}

//a is a max heap                                                                                            
//n is the number of elements the heap currently has before deletion, then decrememted after deletion                                         
//i is the index of the element to be removed.                                             
void remove(int a[], int& n, int i)
{
  //refer to lecture notes
  //throw "The index to be removed is invalid" if i is an invalid index.
  //Call bubbleUp or max_heapify (the lecture notes show 2 possibilities).
  //FYI, I have a total of 10 lines of code in this function. You can have more or less.
  if(i < 0 || i >= n)
    throw "The index to be removed is invalid";

  a[i] = a[n-1];
  n--;

  if (i > 0 && a[i] > a[(i - 1) / 2])
    bubbleUp(a, i);
  else
    max_heapify(a, n, i);
}

int main()
{
  const int MAX = 1000000;
  int ar[MAX];
  clock_t start, end;
  ifstream fin;
  int s = getData(1, 1000000, "Enter a number: ");
  
  fin.open("/cs/slott/cs311/sort.in");

  for(int i = 0; i < s; i++)
    fin >> ar[i];

  fin.close();

  if(!fin)
    exit(1);
  
  start = clock();
  heapSort(ar, s);
  end = clock();

  cout << (end-start)/double(CLOCKS_PER_SEC)*1000 << "MS" << endl;
  
  return 0;
}
