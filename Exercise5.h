#pragma once
#include <iostream>
#include <omp.h>
#include <utility>
#include <vector>
using namespace std;

class Exercise5
{
	public:
		void Start();

	private:
		void PrintVector(vector<double> vectorToDisplay);
		vector<double> Jacobi(vector<vector<double>> coefficients, vector<double> independentTerms, int sampleSize);
		vector<double> JacobiParallel(vector<vector<double>> coefficients, vector<double> independentTerms, int sampleSize, int threadAmount);
		pair<vector<vector<double>>, vector<double>> GenerateEquationSystem(int sampleSize);
		double slowestThreadTime = 0.0;
};
