/************************************************************************
CS311 Kazumi Slott

Your name: Michael Hernandez
Your program number: 16
Hours spent: 1
Describe any difficulties here: understanding the instructions and knowing how to use time complexity

Experiment:                             (in milliseconds)
                                        AlgoA       AlgoB      AlgoC
------------------------------------------------------------------------
Actual Runtimes with 1000 elements    |2.099      |1250.98    |1.723
(Record the 3 runtimes obtained       |           |           |
when you run big-O_file.cpp)          |           |           |
------------------------------------------------------------------------
Expected Runtimes with 2000 elements  |5          |3000       |3.5
(Predict how long each algo would take|           |           |
before you run big-O_file.cpp)        |           |           |
------------------------------------------------------------------------
Actual Runtimes with 2000 elements    |11.456     |9311       |4.333
------------------------------------------------------------------------
Expected Runtimes with 3000 elements  |20         |20000      |7
------------------------------------------------------------------------
Actual Runtimes with 3000 elements    |15.694     |31227      |19.26
------------------------------------------------------------------------

<Question> Did the actual runtimes for 2000 and 3000 match what you expected?
Please explain.
<Your answer here> No, my calculations were completely off.

************************************************************************/

/********************************************************************
//Make your own test client and test your functions thorougly.
//You will submit this header file only. My test client will test your functions.
********************************************************************/


//What is the runtime complexity of this algorithm? O(n^2)
//Even if you cannot get this function to work, you may guess the complexity and provide your answer above.
int algoA(const int a[], int sz)//Don't change the function headers
{
  int sum, maxSum = 0;
  
  for(int i = 0; i < sz; i++)
    {
      sum = 0;
      for(int j = i; j >= 0; j--)
	{
	  sum += a[j];
	  if(sum > maxSum)
	    maxSum = sum;
	}
    }

  return maxSum;
}

//What is the runtime complexity of this algorithm? O(n^3)
//Even if you cannot get this function to work, you may guess the complexity and provide your answer above..
int algoB(const int a[], int sz)
{
  int sum, maxSum = 0;

  for(int i = 0; i < sz; i++)
    {
      for(int j = i; j < sz; j++)
	{
	sum = 0;
	for(int k = j; k >= 0; k--)
	  {
	    sum += a[k];
	    if(sum > maxSum)
	      maxSum = sum;
	  }
      }
    }

  return maxSum;
}

//What is the runtime complexity of this algorithm? O(n^2)
//Even if you cannot get this function to work, you may guess the complexity and provide your answer above..
int algoC(const int a[], int sz)
{
  int sum, maxSum = 0;

   for(int i = 0; i < sz; i++)
    {
      sum = 0;
      for(int j = i; j >= 0; j--)
        {
          sum += a[j];
	  if(sum < 0)
	    sum = 0;
          else if(sum > maxSum)
            maxSum = sum;
        }
    }

  return maxSum;
}
