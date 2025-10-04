/****************
Template created by Kazumi Slott
CS311

Your name: Michael Hernandez
Your programmer number: 16
Hours spent?: 4
Any difficulties?: Understanding insttructions
*****************/

#ifndef AVL_H
#define AVL_H
#include <iostream>
#include <queue>
using namespace std;

//forward declaration of BST class. We need this because BST class is used as a friend in Node. 
//Check your stack_L_T.h if you don't know what to put here.

template <class T>
class AVL;

//Make Node and BST template classes.
//You put the class definition and member function implementations in .h when you use template.  
//If you don't know how to make them template,
//Check page 3 of CS211 "Lec Notes on Exception Handling". I have a template stack class there.
//Also you made stack_L_T.h using template at the beginning of this semester.

template <class T>  //make it a templare class
class Node
{
  friend class AVL<T>; //BST wants to access private members of Node
  
private:
  T el;
  int BF;
  Node* up;
  Node* right;
  Node* left;
public:
  Node() {up = right = left = NULL;}; //default constructor. set right and left to NULL
  Node(const T& e){el = e; BF = 0; up = NULL; right = NULL; left = NULL;}; 
  T getEl() const {return el;} //returns el
  int getBF() const {return BF;}
};

//Make it a template class
template <class T>
class AVL
{
private:
  Node<T>* root; //check stack_L_T.h to see how to declare top

  //You will need 10 private functions here.  WHY private?
  void destroy(Node<T>* p);
  void inOrderPrint(Node<T>* p);
  int getMaxLength(Node<T>* p);
  Node<T>* rightRotation(Node<T>* p);
  Node<T>* leftRotation(Node<T>*  p);
  void balanceTree(Node<T>* p);
  Node<T>* updateBF(Node<T>* q);

 public:
  AVL() {root = NULL;}; //implement constructor here
  ~AVL(); 
  void insertNodeI(const T& e);
  void inOrderPrint();
  void BFTprint();
  int getMaxLength();
};

//implement the member functions in the header if you are making a template class

//destructor.
//If you don't know how to make the destructor, check the following
//CS211 Lec notes on BST recursive functions - destroy and in order traversal
//CS211 Lecture recording - Lecture 4/28(Wed) - BST:: inOrderPrint(), destroy()

template <class T>
AVL<T>::~AVL()
{
  destroy(root);
}

template <class T>
void AVL<T>::destroy(Node<T>* p) //private function. WHY?: So it has the ability to access and change the private members
{
  //destroy all nodes
  if(p == NULL)
    return;

  destroy(p -> left);
  destroy(p -> right);
  delete p;
}

//If you don't know how to make the insert function using recursion, check the following.
//CS211 Lecture Notes on BST – insertNode
//CS211 Lecture recording - Lecture 4/26(Mon) - DLL::deleteFront, BST::insert(), search()

//This is an insert function using iteration.
//You will see insert function using iteration is unwieldy compared to that using recursion above.
//The hemework document "HMWK BST - reveiw of cs211" has a diagram to show how this function works.
template <class T>
void AVL<T>::insertNodeI(const T& e)
{
  Node<T>* newNode = new Node<T>(e);  //Check stack_L_T.h to see how you made a new node.
  Node<T>* p = root;
  Node<T>* parent = NULL; //points to the parent of p. 

  //move p to NULL
  while(p != NULL)
    {
      //parent points to the parent node while p points to the left or right child.
      parent = p; 
      if(e < p -> el) 
	p = p -> left;
      else //p->el <= e
	p = p -> right;
    }

  if(parent == NULL) //tree is empty
      root = newNode;
  else if(e < parent->el) //insert a child as the parent's left child
    {
      parent -> left = newNode;
      newNode -> up = parent;
    }
  else //parent->el <= e //insert a child as the parent's right child
    {
      parent -> right = newNode;
      newNode -> up = parent;
    }

  Node<T>* violator = updateBF(newNode);
  
  if(violator != NULL)
    balanceTree(violator);
}

//If you don't how to make this, check the following
//CS211 Lec notes on BST recursive functions - destroy and in order traversal
//CS211 Lecture recording - Lecture 4/28(Wed) - BST:: inOrderPrint(), destroy()

template <class T>
void AVL<T>::inOrderPrint()
{
  inOrderPrint(root);
}

template <class T> //private function. WHY?: So it has the ability to access and change the private members
void AVL<T>::inOrderPrint(Node<T>* p)
{
  if(p == NULL)
    return;
  inOrderPrint(p -> left);
  cout << p -> el << " -> ";
  inOrderPrint(p -> right);
}

//This function return the maximum length from the root. If there is only one node, this function returns 1.
template <class T>
int AVL<T>::getMaxLength()
{
  return getMaxLength(root);
}

template <class T>
int AVL<T>::getMaxLength(Node<T>* p) //private function. Why?: So it has the ability to access and change the private members
{
  if(p == NULL)
    return 0;

  if(getMaxLength(p -> left) > getMaxLength(p -> right))
     return getMaxLength(p -> left) +1;
  else
    return getMaxLength(p -> right) + 1;
}

template <class T>
void AVL<T>::BFTprint()  //Breadth First Traversal Print
{
  //Use the library's queue. https://cplusplus.com/reference/queue/queue/
  
  //Make sure to include <queue> at the top
  //create a queue obj of POINTERS to Nodes
  std::queue<Node<T>*> q;
  Node<T>* p;
  //algorithm is discussed in lecture

  //NOTICE
  //front() gives you the front element but it doesn't remove it from the queue.
  //pop() removes the front element
  q.push(root);

  while(!q.empty())
    {
      p = q.front();
      
      if(p == root)
	cout << p -> el << " " << p -> BF << " -> ";
      else
	cout << p->el << " " << p->BF << " " << p->up->el << "-->";
      
      q.pop();

      if(p -> left != NULL)
	q.push(p -> left);

      if(p -> right != NULL)
	q.push(p -> right);
    }
}

template <class T>
Node<T>* AVL<T>::updateBF(Node<T>* q)
{
  Node<T>* p = q -> up;

  if(p == NULL)
    return NULL;
  
  if(q == p -> left)
    p -> BF++;
  else
    p -> BF--;

  while(q -> up != p && p -> BF != -2 && p -> BF != 2)
    {
      q = p;
      p = p -> up;

      if(p == NULL)
	return NULL;
      
      if(q -> BF == 0)
	return NULL;
      
      if(q == p -> left)
	p -> BF++;
      else
	p -> BF--;	
    }

  if(p -> BF == -2 || p -> BF == 2)
    return p;

  return NULL;
}

template <class T>
void AVL<T>::balanceTree(Node<T>* p)
{
  Node<T>* parent = p -> up;
  Node<T>* newRoot = NULL;
  int LorR = 2;

  if(parent != NULL)
    {
      if(p == parent -> left)
	LorR = 0;
      else 
	LorR = 1;
    }
	  
  if(p -> BF == 2 && p -> left != NULL && p -> left -> BF == 1)
    {
      newRoot = rightRotation(p);
    }
  else if(p -> BF == -2 && p -> right != NULL && p -> right -> BF == -1)
    {
      newRoot = leftRotation(p);
    }
  else if(p -> BF == 2 && p -> left != NULL && p -> left -> BF == -1)
    {
      p -> left = leftRotation(p -> left);
      newRoot = rightRotation(p);
    }
  else
    {      
      p -> right = rightRotation(p -> right);
      newRoot = leftRotation(p);
    }

  if(newRoot != NULL)
    {
      newRoot -> up = parent;
      
      if(LorR == 0)
	parent -> left = newRoot;
      else if(LorR == 1)
	parent -> right = newRoot;
      else
	root = newRoot;
    }
}

template <class T>
Node<T>* AVL<T>::rightRotation(Node<T>* p)
{
  Node<T>* newRoot;

  newRoot = p -> left;

  p -> left = newRoot -> right;

  if(newRoot -> right != NULL)
    newRoot -> right -> up = p;
  
  newRoot -> right = p;
  p -> up = newRoot;

  newRoot -> up = p -> up;

  p -> BF = getMaxLength(p -> left) - getMaxLength(p -> right);
  newRoot -> BF = getMaxLength(newRoot -> left) - getMaxLength(newRoot -> right);

  return newRoot;
}
  
template <class T>
Node<T>* AVL<T>::leftRotation(Node<T>* p)
{
  Node<T>* newRoot;

  newRoot = p -> right;

  p -> right = newRoot -> left;

  if(newRoot -> left != NULL)
    newRoot -> left -> up = p;

  newRoot -> left = p;
  p -> up = newRoot;

  newRoot -> up = p -> up;

  p -> BF = getMaxLength(p -> right) - getMaxLength(p -> left);
  newRoot -> BF = getMaxLength(newRoot -> right) - getMaxLength(newRoot -> left);
  
  return newRoot;

}

#endif
