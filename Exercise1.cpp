#include "Exercise1.h"


void Exercise1::Start()
{
    unsigned int N;
    unsigned int T;
    cout << "insert vector length" << endl;
    cin >> N;
    cout << "insert therad amount" << endl;
    cin >> T;
    double timeInitSecuential, timeEndSecuential;
    vector<int> x(N), y(N);

    int num_threads;
    double maxThreadTime = 0.0;
    double timeCritIni, timeCritEnd;
    double timeGlobalInit, timeGlobalEnd;
    double* timeThreadsInit, *timeThreadsEnd;
    double* timeBarrier;

    cout << "------------------------------------" << endl;

    // Secuencial
    timeInitSecuential = omp_get_wtime();
    for (int i = 1; i < N; i++) {
        x[i] = y[i - 1] * 2;
        y[i] = y[i] + i;
    }
    timeEndSecuential = omp_get_wtime();



    // Paralel
    timeGlobalInit = omp_get_wtime();
    #pragma omp parallel num_threads(T)
    {
        #pragma omp master
        {
            num_threads = omp_get_num_threads();
            timeThreadsInit = new double[num_threads];
            timeThreadsEnd = new double[num_threads];
            timeBarrier = new double[num_threads];
        }

        #pragma omp barrier

        int thread_number = omp_get_thread_num();

        #pragma omp critical
        {
            timeThreadsInit[thread_number] = omp_get_wtime();
        }

        #pragma omp for //Critical section - each thread executes its own for loop
		for (int i = 1; i < N; i++) {
            x[i] = y[i - 1] * 2;
            y[i] = y[i] + i;
        }

        #pragma omp critical
        {
            timeThreadsEnd[thread_number] = omp_get_wtime();
        }

        #pragma omp barrier

        #pragma omp critical
        {
            timeBarrier[thread_number] = omp_get_wtime();
        }

        #pragma omp barrier

        #pragma omp master
        {
		    for (int i = 0; i < num_threads; i++)
		    {
			    cout << "Thread " << i << " Time in section: " << (timeThreadsEnd[i] - timeThreadsInit[i]) << " seconds" << endl;
                cout << "Thread " << i << " Time in barrier: " << (timeBarrier[i] - timeThreadsEnd[i]) << " seconds" << endl;
            }
        }
    }

    timeGlobalEnd = omp_get_wtime();

    
    cout << "--------------RESULTS--------------" << endl;
    cout << "Secuential Time: " << (timeEndSecuential - timeInitSecuential) << " seconds" << endl;
    cout << "Paralel Time: " << (timeGlobalEnd - timeGlobalInit) << " seconds" << endl;
    cout << "-----------------------------------" << endl;


    // Overhead
    for (int i = 0; i < num_threads; i++)
    {
        double threadTime = timeThreadsEnd[i] - timeThreadsInit[i];

        if (threadTime > maxThreadTime)
        {
            maxThreadTime = threadTime;
        }
    }

    double overhead = (timeGlobalEnd - timeGlobalInit) - maxThreadTime;
    cout << "Overhead Time: " << overhead << " seconds" << endl;


	// Clean up memory
    delete[] timeThreadsInit;
    delete[] timeThreadsEnd;
    delete[] timeBarrier;
}