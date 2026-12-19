#include "Exercise5.h"

void Exercise5::PrintVector(vector<double> vectorToDisplay)
{
	cout << "Vector: ";
	for (double value : vectorToDisplay) {
		cout << value << " ";
	}
	cout << endl;
}

vector<double> Exercise5::Jacobi(int sampleSize)
{
	vector<vector<double>> coefficients(sampleSize, vector<double>(sampleSize));
	vector<double> independentTerms(sampleSize);
	vector<double> solution(sampleSize, 0.0);
	vector<double> nextSolution(sampleSize, 0.0);

	for (int row = 0; row < sampleSize; row++) {
		for (int column = 0; column < sampleSize; column++) {
			coefficients[row][column] = rand() % 10;
		}
		coefficients[row][row] = sampleSize * 10;
		independentTerms[row] = rand() % 100;
	}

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

void Exercise5::Start()
{
	int sampleSize;
	cout << "Insert sample size" << endl;
	cin >> sampleSize;

	vector<double> secuencialSolution = Jacobi(sampleSize);

	cout << "--------------RESULTS--------------" << endl;
    cout << "Secuential Result:" << endl;
	PrintVector(secuencialSolution);
    cout << "Parallel Result:" << endl;
}
