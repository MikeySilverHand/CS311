/***********************************
Template created by Kazumi Slott
CS311
Stack implemented with a LL

Your name here: Michael Hernandez
Your programmer number here: 16
Hours spent: 4
Any problems you had? Explain here: Nothing major, just some small mistakes
###### Don't forget to specify the complexity above each function. ######
******************************************************************************************************************/
#ifndef STACK_L_T_H
#define STACK_L_T_H

#include <iostream> 
using namespace std;

template < class T > //forward declaration needed so we can make stack class a friend of node
class Stack;

template < class T > //forward declaration needed so we can make operator<< a friend of node and Stack
ostream& operator<<(ostream& o, const Stack<T>& s);


template < class T >
class Node
{
  friend class Stack<T>; //Stack class accesses the private members of Node
  friend ostream& operator<< <T>(ostream& o, const Stack<T>& s); //operator<< accesses the private members of Node

 private:
  T elem;
  Node<T>* next;  //check how right and left pointers are declared in BST class --> /cs/slott/cs211/BST_T.h
 public:
  Node(){next = NULL;} //default constructor
  Node(const T& e){elem = e; next = NULL;} //You should set next to NULL too.
};

template <class T>
class Stack
{
  friend ostream& operator<< <T>(ostream& o, const Stack& s); //operator<< accesses the private members of Stack

 private:
  //???? top;
  Node<T>* top;
 //helper functions - private because they won't be called from client
  void destroy();
  void copy(const Stack& source);

 public:
  Stack(){top = NULL;} //Implement a small function inside the class definition 
  Stack(const Stack& other);
  ~Stack();
  Stack& operator=(const Stack& rhs); //rhs = right hand side of the operator   LHS_obj = RHS_obj
  bool empty() const{return top == NULL;} //implement a small function inside the class definition
  void push (const T& val);
  void pop();
  T& getTop(); //Return type is T& so client can change the top value
  const T& getTop() const; //A const object needs to call a const member function
  bool operator==(const Stack& other); //sees if they have the same values
  
  //Make an empty exception class here. Underflow or/and Overflow? - You need to figure out where to throw an exception - I am throwing in 3 functions.
  class Underflow{};
};


//Complexity of this operation: O(1)
template <class T>
void Stack<T>::push(const T& val)
{
   //FYI, I have 3 lines of code here. You may have less or more.
   //To make a new Node when the Node class is a template class, check insertNode() in /cs/slott/cs211/BST_T.h 
  Node<T>* temp = top; //to get the value from top before filling it with val
  top = new Node<T>(val);
  top -> next = temp;
}


//Complexity of this operation: O(1)
template <class T>
void Stack<T>::pop()
{
  //throw an exception if the stack is empty. (You shouldn't call pop if the stack is empty.)
  if(top == NULL)
    throw Stack::Underflow();//exception
  else//if there isnt an exception then move the pointer and create a temp so you dont delete it and have a dangliung pointer
    {
      Node<T>* temp = top;//makes a temp pointer point at a node then moves top down one to be able to delete the node
      top = top -> next;
      delete temp;
    }
}


//Complexity of this operation: O(1)
template <class T>
T& Stack<T>::getTop()
{
  //thrown an exception if the stack is empty. You shouldn't call getTop if empty.
  if(top == NULL)
    throw Stack::Underflow();
  else
    return top -> elem; //return the top element. Since the return type is T&, the client can change the top element.
}



//Complexity of this operation: O(1)
template <class T>
const T& Stack<T>::getTop() const
{
  //thrown an exception if the stack is empty. You shouldn't call getTop if empty.
  if(top == NULL)
    throw Stack::Underflow();
  else
    return top -> elem; // same as the getTop() above. We need to provide this so a const object can call getTop(). Recall a const object can only call const member functions.
}



//This function will show all the elements in the stack in the following format.
//cout << stackObj; <== This cout is calling the following function. same as operator<<(cout, stackObj); 
//Recall operator<< cannot be a member function because the LHS of the operator (<<) is not a stack object (it's cout, an ostream object). 
//     --- Top ---
//     2
//     1
//     --- Bottom ---

//Complexity of this operation: O(n)
template <class T>
ostream& operator<<(ostream& o, const Stack<T>& s)
{
  
  //print from top to bottom.
  Node<T>* temp;
  temp = s.top;
  
  o << "--- Top ---" << endl;

  while(temp != NULL)//create a temp pointer and have it traverse throught the stack
    {
      o << temp -> elem << endl;
      temp = temp -> next;
    }

  o << "--- Bottom ---" << endl;

  return o;
}



template <class T>
Stack<T>::~Stack()
{
  destroy(); 
}

//helper function - called from destructor and operator=
//Complexity of this operation: O(n)
template<class T>
void Stack<T>::destroy() //This function will be called by destructor and operator=
{
  Node<T>* temp;
  //destroy all nodes
  while(top != NULL)//similar to the display function but just delete it instead of outputing
    {
      temp = top;//the same as pop
      top = top -> next;
      delete temp;
    }
}


//Complexity of this operation: O(1)
template <class T>
Stack<T>& Stack<T>::operator=(const Stack& rhs) //rhs = right hand side of the operator
{
  //good reading from cal tech
  //http://courses.cms.caltech.edu/cs11/material/cpp/donnie/cpp-ops.html
  //Notice that the returned reference is not declared const (Stack<T>&). 
  //This can be a bit confusing, because it allows you to write crazy stuff like this: (s1 = s2) = s3;


  //deep copy
  if(this != &rhs)//Check the addresses of the left and right objects. If they are the same, you are trying to assign the same object   s = s;
              //You copy only if the left object is not the same as the right object.
    {
      //destroy any memory space "this" is using. "this" may have elements already. call destroy
      this->destroy();
      //call copy
      this->copy(rhs);
    }
  return *this; //return the "this" object (not the address of the "this" object). Notice the return type is not void. 
                  //By returning the this object, we can use multiple assignment operators. 
                  //s1 = s2 = s3; same as s1 = s2.operator=(s3);  Now you can see why operator=() needs to return the this object (s2). 
}



//Complexity of this operation: O(n)
//helper fuction. called from operator= and copy constructor
template <class T>
void Stack<T>::copy(const Stack& source) //source is the stack object copied from. 
{
  //"this" object ends up having the same values from source
  //Make sure this function won't crush when the source stack is empty. If the source stack is empty, "this" stack is also empty 
  //The complexity of this function should be O(n). If you implement this function by calling push(), the complexity will probably be O(n^2).
  //Make this function without calling push().
  if(source.top == NULL)
    {
      this->top = NULL;
      return;
    }
  
  this-> top = new Node<T>(source.top-> elem);//makes the source and this tops easier to use as pointers
  Node<T>* currentThis = this-> top;
  Node<T>* currentSource = source.top-> next;
  
  while(currentSource != NULL)//traverses through all of source and copies it over to this
    {
      currentThis-> next = new Node(currentSource-> elem);
      currentThis = currentThis-> next;
      currentSource = currentSource-> next;
    }
}



//Complexity of this operation: O(n)
//copy constructor
template <class T>
Stack<T>::Stack(const Stack& other)
{
  //This is a copy constructor. This new object will get the same values as the other object. 
  //You still need to initialize the data member, top.
  this-> top = NULL;

  //Then you can call the copy function
  this-> copy(other);
}



//Complexity of this operation: O(n)
template <class T>
bool Stack<T>::operator==(const Stack& other)
{
  //This function will return true if the two linked lists have the same values. Otherwise, it returns false.
  if(this == &other)
    return true;

  Node<T>* currentThis = this-> top;
  Node<T>* currentOther = other.top;

  while(currentThis != NULL && currentOther != NULL)//similar to copy but just check to see if they arent the same then traverses down down stacks
    {
      if(currentThis -> elem != currentOther -> elem)
	return false;
      currentThis = currentThis -> next;
      currentOther = currentOther -> next;
    }
  
  return (currentThis == NULL && currentOther == NULL); //sees if they are the same length if not then return false
}


#endif // end the definition here
