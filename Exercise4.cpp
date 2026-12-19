#include "Exercise4.h"


vector<int> Exercise4::GenerateArray(int length)
{
	vector<int> newArray(length, 0);
	for (int i = 0; i < length; i++) {
		newArray[i] = rand() % 100; // Fill with random values between 0 and 99
	}

	return newArray;
}

void Exercise4::PrintArray(vector<int> arrayToDisplay)
{
	cout << "Array: ";
	for (int num : arrayToDisplay) {
		cout << num << " ";
	}
	cout << endl;
}

void Exercise4::Start()
{
	unsigned int ThreadAmount;
	unsigned int ArrayLength;
	cout << "insert thread amount" << endl;
	cin >> ThreadAmount;
	cout << "insert array length" << endl;
	cin >> ArrayLength;

	vector<int> myArray = GenerateArray(ArrayLength);
	vector<int> arraySecuential = myArray;
	vector<int> arrayParallel = myArray;

	int total_thread_amount;
	double slowestThreadTime = 0.0;
	double timeInitSecuential, timeEndSecuential;
	double timeInitParallel, timeEndParallel;
	double* timeInitForLoop, * timeEndForLoop;
	bool parallelSwapped = false;
	bool secuentialSwapped = false;


	// Secuencial (Bubble Sort)
	int arraySize = arraySecuential.size();
	timeInitSecuential = omp_get_wtime();
	for (int i = 0; i < arraySize - 1; i++) {
		secuentialSwapped = false;
		for (int j = 0; j < arraySize - i - 1; j++) {
			if (arraySecuential[j] > arraySecuential[j + 1]) {
				swap(arraySecuential[j], arraySecuential[j + 1]);
				secuentialSwapped = true;
			}
		}
		if (!secuentialSwapped) break;
	}
	timeEndSecuential = omp_get_wtime();


	// Paralel (Bubble Sort)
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
		for (int i = 0; i < arraySize - 1; i++) {

			#pragma omp single
			{
				parallelSwapped = false;
			}

			#pragma omp for ordered reduction(||:parallelSwapped)
			for (int j = 0; j < arraySize - i - 1; j++) {

				#pragma omp ordered
				{
					if (arrayParallel[j] > arrayParallel[j + 1]) {
						swap(arrayParallel[j], arrayParallel[j + 1]);
						parallelSwapped = true;
					}
				}
			}

			if (!parallelSwapped) {
				break;
			}
		}
		timeEndForLoop[current_thread_number] = omp_get_wtime();
	}
	timeEndParallel = omp_get_wtime();


	// Overhead
	for (int i = 0; i < total_thread_amount; i++)
	{
		double threadTime = timeEndForLoop[i] - timeInitForLoop[i];
		if (threadTime > slowestThreadTime) slowestThreadTime = threadTime;
	}

	bool sameResult = true;
	for (int i = 0; i < arraySize; i++) {
		if (arraySecuential[i] != arrayParallel[i]) {
			sameResult = false;
			break;
		}
	}


	cout << "--------------RESULTS--------------" << endl;
	printf("Thread Amount: %u, Array Length: %u\n", ThreadAmount, ArrayLength);
	printf("Same Result: %s\n", sameResult ? "Yes" : "No");
	cout << "Secuential Result:" << endl;
	PrintArray(arraySecuential);
	cout << "Paralel Result:" << endl;
	PrintArray(arrayParallel);
	cout << "-----------------------------------" << endl;
	printf("Secuential Time: %f seconds\n", timeEndSecuential - timeInitSecuential);
	printf("Parallel Time: %f seconds\n", timeEndParallel - timeInitParallel);
	printf("For loop average time: %f seconds\n", slowestThreadTime);
	printf("Overhead Time: %f seconds\n", (timeEndParallel - timeInitParallel) - slowestThreadTime);


	// Clean up memory
	delete[] timeInitForLoop;
	delete[] timeEndForLoop;
}
