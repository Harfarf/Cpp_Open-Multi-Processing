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
    double timeCritIni, timeCritEnd;
    double timeParallelInit, timeParalelEnd;
    double* timeThreadsInit, * timeThreadsEnd;
    double* timeBarrierInit, * timeBarrierEnd;
    double slowestThreadTime = 0.0;
    double slowestBarrierTime = 0.0;

    cout << "------------------------------------" << endl;

    // Secuencial
    timeInitSecuential = omp_get_wtime();
    for (int i = 1; i < N; i++) {
        x[i] = y[i - 1] * 2;
        y[i] = y[i] + i;
    }
    timeEndSecuential = omp_get_wtime();



    // Paralel
    timeParallelInit = omp_get_wtime();
    #pragma omp parallel num_threads(T)
    {
        #pragma omp master
        {
            num_threads = omp_get_num_threads();
            timeThreadsInit = new double[num_threads];
            timeThreadsEnd = new double[num_threads];
            timeBarrierInit = new double[num_threads];
            timeBarrierEnd = new double[num_threads];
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
            timeBarrierInit[thread_number] = omp_get_wtime();
        }

        #pragma omp barrier

        #pragma omp critical
        {
            timeBarrierEnd[thread_number] = omp_get_wtime();
        }

        #pragma omp master
        {
            for (int i = 0; i < num_threads; i++)
            {
                cout << "Thread " << i << " Time in section: " << (timeThreadsEnd[i] - timeThreadsInit[i]) << " seconds" << endl;
                cout << "Thread " << i << " Time in barrier: " << (timeBarrierEnd[i] - timeBarrierInit[i]) << " seconds" << endl;
            }
        }
    }

    timeParalelEnd = omp_get_wtime();


    // Overhead
    for (int i = 0; i < num_threads; i++)
    {
        double threadTime = timeThreadsEnd[i] - timeThreadsInit[i];
        double barrierTime = timeBarrierEnd[i] - timeBarrierInit[i];

        if (threadTime > slowestThreadTime)
        {
            slowestThreadTime = threadTime;
        }

        if (barrierTime > slowestBarrierTime)
        {
            slowestBarrierTime = barrierTime;
        }
    }

    double overhead = (timeParalelEnd - timeParallelInit) - slowestThreadTime - slowestBarrierTime;



    cout << "--------------RESULTS--------------" << endl;
    cout << "Secuential Time: " << (timeEndSecuential - timeInitSecuential) << " seconds" << endl;
    cout << "Paralel Time: " << (timeParalelEnd - timeParallelInit) << " seconds" << endl;
    cout << "-----------------------------------" << endl;
    cout << "Estimated parallel region creation/destruction overhead (" << num_threads << " threads): " << overhead << " seconds" << endl;
    cout << "-----------------------------------" << endl;



	// Clean up memory
    delete[] timeThreadsInit;
    delete[] timeThreadsEnd;
    delete[] timeBarrierInit;
    delete[] timeBarrierEnd;
}