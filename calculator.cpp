#include <iostream>
#include "stack_L_T.h"
using namespace std;

int priority(char symbol)
{
  if(symbol == '*' || symbol == '/')//check if it is priority 2
    return 2;
  else if(symbol == '+' || symbol == '-')//check if it is priority 1
    return 1;

  return 0;
}

int ifOperator(char symbol)
{ 
  if(symbol == '*' || symbol == '/' || symbol == '+' || symbol == '-')//if it is a operator than run the priority function
    return priority(symbol);
  
  return 0;
}

bool ifOperand(char number)
{
  return(number >= '0' && number <= '9');//check to see if it is a operand by seeing if it is between the ascii values
}

void inToPost(Stack<char>& s, string& p)
{
  string temp = p;
  char token;
  int n1, n2;

  p = "";

  for(int i = 0; i < temp.length(); i++)//go through all of the characters in the infix expression
    {
      token = temp[i];

      n1 = ifOperator(token);
      
      if(ifOperand(token))//see if it is a operand
	p += token;
      else if(n1)//see if it is a operator that is not a parenthesis
	{
	  while(!s.empty() && n1 <= priority(s.getTop()))//see if it is equal to or higher to pop
	    {
	      p += s.getTop();
	      s.pop();
	    }

	  s.push(token);//push token in
	}
      else if(token == '(')//if it is a left parenthesis
	s.push(token);
      else if(token == ')')//if it is a right parenthesis
	{ 
	  while(!s.empty() && s.getTop() != '(')//pop all of the way until it reaches left parenthesis and appends them
	    {
	      p += s.getTop();
	      s.pop();
	    }
	  if(s.empty())
	    throw "The expression is in a wrong format ";
	  
	  s.pop();
	}
      else//exception
	throw "The expression is in a wrong format ";
    }
  
  while(!s.empty())//pop the remainding values
    {
      if(s.getTop() == '(')//make sure it isn't a parenthesis
	throw "The expression is in a wrong format ";
	
      p += s.getTop();
      s.pop();
    }
}


double postToAnswer(Stack<double>& s, string p)
{
  double answer, n1, n2;
  char token;

  for(int i = 0; i < p.length(); i++)//go through the postfix expression
    {
      token = p[i];

      if(ifOperand(token))//if it is an operand convert it to a int
	s.push(token - '0');
      else//do the math and pop the two ints
	{
	  if(s.empty())
	    throw "The expression is in a wrong format ";
	  
	  n2 = s.getTop();
	  s.pop();
	  
	  if(s.empty())
            throw "The expression is in a wrong format ";

	  n1 = s.getTop();
          s.pop();

	  switch(token)
	    {
	    case '*': s.push(n1*n2);//do mult
	      break;
	    case '/'://do divide
	      if(n2 == 0)
		throw Stack<double>::Underflow();
	      s.push(n1/n2);
	      break;
	    case '+': s.push(n1+n2);//do add
	      break;
	    case '-': s.push(n1-n2);//do sub
	      break;
	    }
	}
    }

  if(s.empty())//there is nothing in stack
    throw "The expression is in a wrong format ";

  answer = s.getTop();
  s.pop();

  return answer;

  if(!s.empty())//if there are values left in the stack
    throw "The expression is in a wrong format ";
}

int main()
{
  Stack<char> s;
  Stack<double> evalStack;
  string postfix;
  
  cin >> postfix;

  try//make sure no excpetions are thrown
    {
      inToPost(s, postfix);

      cout << postfix << endl;
      
      cout << postToAnswer(evalStack, postfix) << endl;
    }
  catch(Stack<double>::Underflow)//exceptions
    {
      cout << "The expression is in a wrong format " << endl;
    }
  catch(const char* msg)
    {
      cout << msg << endl;
    }
  
  return 0;
}
