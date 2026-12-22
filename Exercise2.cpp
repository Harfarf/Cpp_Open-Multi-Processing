#include "Exercise2.h"

vector<vector<double>> Exercise2::GenerateMatrix(int rows, int columns)
{
    vector<vector<double>> matrix(rows, vector<double>(columns));
    for (int row = 0; row < rows; row++) {
        for (int column = 0; column < columns; column++) {
            matrix[row][column] = rand() % 100; // Fill with random values between 0 and 99
        }
    }
    return matrix;
}

void Exercise2::Start()
{
    unsigned int ThreadAmount;
    unsigned int MatrixRows;
	unsigned int MatrixColums;
    cout << "insert thread amount" << endl;
    cin >> ThreadAmount;
    cout << "insert matrix rows" << endl;
    cin >> MatrixRows;
    cout << "insert matrix columns" << endl;
    cin >> MatrixColums;


    int total_thread_amount;
    double slowestThreadTime = 0.0;
    double matrixAverage = 0;
    double matrixAverageParallel = 0;
	vector<vector<double>> matrix = GenerateMatrix(MatrixRows, MatrixColums);
    double timeInitSecuential, timeEndSecuential;
    double timeInitParallel, timeEndParallel;
    double* timeInitForLoop, * timeEndForLoop;


    // Secuencial
    timeInitSecuential = omp_get_wtime();
    for (int row = 0; row < MatrixRows; row++) {
        for (int column = 0; column < MatrixColums; column++) {
            matrixAverage += matrix[row][column];
        }
    }
    matrixAverage /= (MatrixRows * MatrixColums);
    timeEndSecuential = omp_get_wtime();


    // Parallel
    timeInitParallel = omp_get_wtime();
    #pragma omp parallel num_threads(ThreadAmount)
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
        #pragma omp for collapse(2) reduction(+:matrixAverageParallel)
		for (int row = 0; row < MatrixRows; row++) {
			for (int column = 0; column < MatrixColums; column++) {
                matrixAverageParallel += matrix[row][column];
			}
		}
        timeEndForLoop[current_thread_number] = omp_get_wtime();

        #pragma omp single
        {
		    matrixAverageParallel /= (MatrixRows * MatrixColums);
        }

    }
	timeEndParallel = omp_get_wtime();



    // Overhead
    for (int i = 0; i < total_thread_amount; i++)
    {
        double threadTime = timeEndForLoop[i] - timeInitForLoop[i];
        if (threadTime > slowestThreadTime) slowestThreadTime = threadTime;
    }



    cout << "--------------RESULTS--------------" << endl;
    printf("Thread Amount: %u, Matrix Size: %u x %u\n", ThreadAmount, MatrixRows, MatrixColums);
	printf("Matrix Average (Secuential): %f\n", matrixAverage);
	printf("Matrix Average (Parallel): %f\n", matrixAverageParallel);
    cout << "-----------------------------------" << endl;
    printf("Secuential Time: %f seconds\n", timeEndSecuential - timeInitSecuential);
	printf("Parallel Time: %f seconds\n", timeEndParallel - timeInitParallel);
	printf("For loop average time: %f seconds\n", slowestThreadTime);
	printf("Overhead Time: %f seconds\n", (timeEndParallel - timeInitParallel) - slowestThreadTime);


    // Clean up memory
    delete[] timeInitForLoop;
    delete[] timeEndForLoop;

}