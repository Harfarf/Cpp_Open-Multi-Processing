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
	int total_thread_amount;
	double* timeInitForLoop, * timeEndForLoop;
	slowestThreadTime = 0.0;

	#pragma omp parallel num_threads(threadAmount)
	{
		#pragma omp master
		{
			total_thread_amount = omp_get_num_threads();
			timeInitForLoop = new double[total_thread_amount];
			timeEndForLoop = new double[total_thread_amount];
		}

		#pragma omp barrier
		int current_thread_number = omp_get_thread_num();

		timeInitForLoop[current_thread_number] = omp_get_wtime();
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
		timeEndForLoop[current_thread_number] = omp_get_wtime();
	}

	// Overhead
	for (int i = 0; i < total_thread_amount; i++)
	{
		double threadTime = timeEndForLoop[i] - timeInitForLoop[i];
		if (threadTime > slowestThreadTime) slowestThreadTime = threadTime;
	}

	// Clean up memory
	delete[] timeInitForLoop;
	delete[] timeEndForLoop;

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

	double timeInitSecuential, timeEndSecuential;
	double timeInitParallel, timeEndParallel;
	vector<double> sequentialSolution;
	vector<double> parallelSolution;

	// Secuencial
	timeInitSecuential = omp_get_wtime();
	sequentialSolution = Jacobi(coefficients, independentTerms, sampleSize);
	timeEndSecuential = omp_get_wtime();

	// Parallel
	timeInitParallel = omp_get_wtime();
	parallelSolution = JacobiParallel(coefficients, independentTerms, sampleSize, threadAmount);
	timeEndParallel = omp_get_wtime();

	cout << "--------------RESULTS--------------" << endl;
	printf("Thread Amount: %d, Sample Size: %d\n", threadAmount, sampleSize);
	cout << "Secuential Result:" << endl;
	PrintVector(sequentialSolution);
	cout << "Parallel Result:" << endl;
	PrintVector(parallelSolution);
	cout << "-----------------------------------" << endl;
	printf("Secuential Time: %f seconds\n", timeEndSecuential - timeInitSecuential);
	printf("Parallel Time: %f seconds\n", timeEndParallel - timeInitParallel);
	printf("For loop average time: %f seconds\n", slowestThreadTime);
	printf("Overhead Time: %f seconds\n", (timeEndParallel - timeInitParallel) - slowestThreadTime);
}
