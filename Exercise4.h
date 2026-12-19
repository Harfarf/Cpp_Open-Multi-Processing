#pragma once
#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

class Exercise4
{
	public:
		void Start();

	private:
		vector<int> GenerateArray(int length);
		void PrintArray(vector<int> arrayToDisplay);
};
