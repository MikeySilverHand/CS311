/********************************
The following mySwap works like the swap function in the library.

Your name: Michael Hernandez
Your programmer number: 16
Hours spent: 2
Any difficulties?: Not much
********************************/

template <class T>
void mySwap(T& n1, T& n2)
{
  T temp;

  temp = n1;
  n1 = n2;
  n2 = temp;
}
