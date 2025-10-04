#include <iostream>
#include "stack_L_T.h"
using namespace std;

int priority(char symbol)
{
  if(symbol == '*' || symbol == '/')
    return 2;
  else if(symbol == '+' || symbol == '-')
    return 1;
  return 0;
}

int ifOperator(char symbol)
{
  if(symbol == '*' || symbol == '/' || symbol == '+' || symbol == '-')
    return priority(symbol);
  return 0;
}

bool ifOperand(char number)
{
  return (number >= '0' && number <= '9');
}

void inToPost(Stack<char>& s, string& p)
{
  string temp = p;
  char token, tempToken;
  int n1, n2;
  p = "";
  for(int i = 0; i < temp.length(); i++)
  {
    token = temp[i];
    n1 = ifOperator(token);
    if(ifOperand(token))
      p += token;
    else if(n1)
    {
      while(!s.empty() && priority(s.getTop()) >= n1)
      {
        p += s.getTop();
        s.pop();
      }
      s.push(token);
    }
    else if(token == '(')
      s.push(token);
    else if(token == ')')
    {
      while(!s.empty() && s.getTop() != '(')
      {
        p += s.getTop();
        s.pop();
      }
      if(s.empty())
        throw "The expression is in a wrong format";
      s.pop();
    }
    else
      throw "The expression is in a wrong format";
  }
  while(!s.empty())
  {
    if(s.getTop() == '(')
      throw "The expression is in a wrong format";
    p += s.getTop();
    s.pop();
  }
}

double postToAnswer(Stack<double>& s, string p)
{
  double answer, n1, n2;
  char token;
  for(int i = 0; i < p.length(); i++)
  {
    token = p[i];
    if(ifOperand(token))
      s.push(token - '0');
    else
    {
      if(s.empty())
        throw "The expression is in a wrong format";
      n2 = s.getTop(); s.pop();
      if(s.empty())
        throw "The expression is in a wrong format";
      n1 = s.getTop(); s.pop();
      switch(token)
      {
        case '*': s.push(n1 * n2); break;
        case '/': if(n2 == 0) throw Stack<double>::Underflow(); s.push(n1 / n2); break;
        case '+': s.push(n1 + n2); break;
        case '-': s.push(n1 - n2); break;
      }
    }
  }
  if(s.empty())
    throw "The expression is in a wrong format";
  answer = s.getTop();
  s.pop();
  if(!s.empty())
    throw "The expression is in a wrong format";
  return answer;
}

int main()
{
  Stack<char> s;
  Stack<double> evalStack;
  string postfix;
  cin >> postfix;
  try
  {
    inToPost(s, postfix);
    cout << postfix << endl;
    cout << postToAnswer(evalStack, postfix) << endl;
  }
  catch(Stack<double>::Underflow)
  {
    cout << "The expression is in a wrong format" << endl;
  }
  catch(const char* msg)
  {
    cout << msg << endl;
  }
  return 0;
}
