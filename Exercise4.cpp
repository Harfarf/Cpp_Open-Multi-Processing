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
	PrintArray(myArray);


	// Secuencial (Bubble Sort)
	bool secuentialSwapped;
	int arraySize = arraySecuential.size();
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


	// Paralel (Bubble Sort)
	#pragma omp parallel num_threads(ThreadAmount)
	{
		for (int i = 0; i < arraySize - 1; i++) {

			bool parallelSwapped = false;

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
	}


	cout << "--------------RESULTS--------------" << endl;
	cout << "Secuential Result:" << endl;
	PrintArray(arraySecuential);
	cout << "Paralel Result:" << endl;
	PrintArray(arrayParallel);
	cout << "-----------------------------------" << endl;
}
