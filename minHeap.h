/*****************************************************
Template prepared by Kazumi Slott
CS311
min heap class

Your name: Michael Hernandez
Your programmer number: 16
Hours spent making and testing your min heap class: 3
An y difficulties?: Understanding instructions
*******************************************************/
#ifndef MINHEAP_H
#define MINHEAP_H
#include <iostream> //for operator<<()
using namespace std;
//#include "swap.h" //for mySwap().  If you didn't create it, you can use the library's swap()

template <class T>
class minHeap;

template <class T>
ostream& operator<<(ostream& o, const minHeap<T>& h);

template <class T>
class minHeap
{
  friend ostream& operator<< <T>(ostream& o, const minHeap<T>& h);
private:
  T* ar; //dynamic array
  int capacity; //the size of ar
  int num; //the number of elements I have in ar
public:
  minHeap(){ar = NULL; capacity = 0; num = 0;}
  minHeap(int c);
  ~minHeap(){if(ar!=NULL)delete [] ar;}
  void min_heapify(int i);
  //void build_min_heap(); //no need to implement this. We won't use it for our application.
  void bubbleUp(int i);
  void insert(const T& el);
  int find(const T& key) const;
  void remove(int i);
  T getMin();
  T& getElem(int i);
  const T& getElem(int i) const;
  int getCap() const {return capacity;};
  int getNum() const {return num;};
  void updateElem(int i, const T& newValue);

  class Underflow{};
  class Overflow{};
  class BadIndex{};
  class NotFound{};
};


//You need to implement all the memeber functions above.  Don't forget operator<<().
template<class T>
minHeap<T>::minHeap(int C)
{
  ar = new T[C];
  capacity = C;
  num = 0;
}

template<class T>
void minHeap<T>::min_heapify(int i)
{
  int l = 2*i +1; //the index of the left child of i
  int r = 2*i +2; //the index of the right child of i
  int smallest = i; //the index of the smallest value among the values at i, l and r

  if(l < num && ar[l] < ar[smallest])
    smallest = l;

  if(r < num && ar[r] < ar[smallest])
    smallest = r;

  //The largest is either the right or left child. We need to exchange the parent wi\
th it.
  if(smallest != i)
    {
      //exchange the 2 values
      mySwap(ar[i], ar[smallest]);
      min_heapify(smallest);
    }
}

template<class T>
void minHeap<T>::bubbleUp(int i)
{
 while(i > 0 && ar[(i-1)/2] > ar[i])
    {
      {
        mySwap(ar[i], ar[(i-1)/2]);
        i = (i-1)/2;
      }
    }
}

template<class T>
void minHeap<T>::insert(const T& el)
{
  if(num == capacity)
    throw Overflow(); //"The array is full";

  ar[num] = el;
  num++;

  bubbleUp(num-1);
}

template <class T>
int minHeap<T>::find(const T& key) const
{
  for(int i = 0; i < num; i++) 
    if(ar[i] == key)
      return i;

  //The element doesn't exist 
  throw NotFound();// "The element doesn't exist";                                                                                             
}

template <class T>
void minHeap<T>::remove(int i)
{
  if(i < 0 || i >= num)
    throw BadIndex(); //"The element doesn't exist";

  mySwap(ar[i], ar[num-1]);
  num--;

  if(i > 0 && ar[i] < ar[(i - 1) / 2])
    bubbleUp(i);
  else
    min_heapify(i);
}

template <class T>
T minHeap<T>::getMin()
{
  T number;
  
  if(num == 0)
      throw Underflow();
  //This function removes the top element and returns it.
  //You should be calling remove()
  number = ar[0];
  remove(0);

  return number;
}

template <class T>
ostream& operator<<(ostream& o, const minHeap<T>& h)
{
  /*
  if(h.num == 0)
    cout << "none";
  */
  
  for(int i = 0; i < h.capacity; i++)
  {
    o << h.ar[i];
    
    if (i < h.capacity - 1)
      o << " ";
  }

  return o;
}

template <class T>
T& minHeap<T>::getElem(int i)
{
  if(i < 0 || i >= capacity)
    throw BadIndex();
    
  return ar[i];
}

template <class T>
const T& minHeap<T>::getElem(int i) const
{
  if(i < 0 || i >= capacity)
    throw BadIndex();
  
  return ar[i];
}

template <class T>
void minHeap<T>::updateElem(int i, const T& newValue)
{
  if(i < 0 || i >= capacity)
    throw BadIndex();
  
  ar[i] = newValue;
  
  if(i > 0 && ar[i] < ar[(i - 1) / 2])
    bubbleUp(i);
  else
    min_heapify(i);
  
}

#endif
