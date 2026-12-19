#include "Exercise5.h"

pair<vector<vector<double>>, vector<double>> Exercise5::GenerateEquationSystem(int sampleSize)
{
	vector<vector<double>> coefficients(sampleSize, vector<double>(sampleSize));
	vector<double> independentTerms(sampleSize);
	for (int row = 0; row < sampleSize; row++) {
		for (int column = 0; column < sampleSize; column++) {
			coefficients[row][column] = rand() % 10;
		}
		coefficients[row][row] = sampleSize * 10;
		independentTerms[row] = rand() % 100;
	}
	return {coefficients, independentTerms};
}

void Exercise5::PrintVector(vector<double> vectorToDisplay)
{
	cout << "Vector: ";
	for (double value : vectorToDisplay) {
		cout << value << " ";
	}
	cout << endl;
}

vector<double> Exercise5::Jacobi(vector<vector<double>> coefficients, vector<double> independentTerms, int sampleSize)
{
	vector<double> solution(sampleSize, 0.0);
	vector<double> nextSolution(sampleSize, 0.0);

	for (int iteration = 0; iteration < 100; iteration++) {
		for (int row = 0; row < sampleSize; row++) {
			double sumWithoutDiagonal = 0.0;
			for (int column = 0; column < sampleSize; column++) {
				if (column != row) {
					sumWithoutDiagonal += coefficients[row][column] * solution[column];
				}
			}
			nextSolution[row] = (independentTerms[row] - sumWithoutDiagonal) / coefficients[row][row];
		}

		for (int row = 0; row < sampleSize; row++) {
			solution[row] = nextSolution[row];
		}
	}

	return solution;
}

vector<double> Exercise5::JacobiParallel(vector<vector<double>> coefficients, vector<double> independentTerms, int sampleSize, int threadAmount)
{
	vector<double> parallelSolution(sampleSize, 0.0);
	vector<double> nextSolution(sampleSize, 0.0);

	#pragma omp parallel num_threads(threadAmount)
	{
		for (int iteration = 0; iteration < 100; iteration++) {
			#pragma omp for
			for (int row = 0; row < sampleSize; row++) {
				double sumWithoutDiagonal = 0.0;
				for (int column = 0; column < sampleSize; column++) {
					if (column != row) {
						sumWithoutDiagonal += coefficients[row][column] * parallelSolution[column];
					}
				}
				nextSolution[row] = (independentTerms[row] - sumWithoutDiagonal) / coefficients[row][row];
			}

			#pragma omp for
			for (int row = 0; row < sampleSize; row++) {
				parallelSolution[row] = nextSolution[row];
			}
		}
	}

	return parallelSolution;
}



void Exercise5::Start()
{
	int threadAmount;
	int sampleSize;
	cout << "insert thread amount" << endl;
	cin >> threadAmount;
	cout << "insert sample size" << endl;
	cin >> sampleSize;

	auto [coefficients, independentTerms] = GenerateEquationSystem(sampleSize);

	vector<double> sequentialSolution = Jacobi(coefficients, independentTerms, sampleSize);
	vector<double> parallelSolution = JacobiParallel(coefficients, independentTerms, sampleSize, threadAmount);

	cout << "--------------RESULTS--------------" << endl;
	printf("Thread Amount: %d, Sample Size: %d\n", threadAmount, sampleSize);
	cout << "Secuential Result:" << endl;
	PrintVector(sequentialSolution);
	cout << "Parallel Result:" << endl;
	PrintVector(parallelSolution);
}
