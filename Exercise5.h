#pragma once
#include <iostream>
#include <vector>
using namespace std;

class Exercise5
{
	public:
		void Start();
		void PrintVector(vector<double> vectorToDisplay);
		vector<double> Jacobi(int sampleSize);
};
