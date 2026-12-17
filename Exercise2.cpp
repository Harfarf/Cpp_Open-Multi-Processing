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

	vector<vector<double>> matrix = GenerateMatrix(MatrixRows, MatrixColums);

    // Secuencial
    double matrixAverage = 0;
    for (int row = 0; row < MatrixRows; row++) {
        for (int column = 0; column < MatrixColums; column++) {
            matrixAverage += matrix[row][column];
        }
    }
    matrixAverage /= (MatrixRows * MatrixColums);

    // Paralel
    double matrixAverageParalel = 0;
    #pragma omp parallel num_threads(ThreadAmount)
    {
        #pragma omp for collapse(2) reduction(+:matrixAverageParalel)
		for (int row = 0; row < MatrixRows; row++) {
			for (int column = 0; column < MatrixColums; column++) {
                matrixAverageParalel += matrix[row][column];
			}
		}

        #pragma omp barrier

        #pragma omp single
        {
		    matrixAverageParalel /= (MatrixRows * MatrixColums);
        }

    }

    cout << "--------------RESULTS--------------" << endl;
	printf("Matrix Average (Secuential): %f\n", matrixAverage);
	printf("Matrix Average (Parallel): %f\n", matrixAverageParalel);
}