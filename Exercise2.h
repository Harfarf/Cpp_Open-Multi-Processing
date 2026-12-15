#pragma once
#include <iostream>
#include <omp.h>
#include <vector>
using namespace std;

class Exercise2
{
	public:
		void Start();
		vector<vector<double>> GenerateMatrix(int rows, int columns);
};

