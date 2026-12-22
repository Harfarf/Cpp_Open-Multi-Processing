#include "Exercise1.h"


void Exercise1::Start()
{
    unsigned int VectorLength;
    unsigned int ThreadAmount;
    cout << "insert vector length" << endl;
    cin >> VectorLength;
    cout << "insert thread amount" << endl;
    cin >> ThreadAmount;

    double timeInitSecuential, timeEndSecuential;
    vector<int> x(VectorLength), y(VectorLength);

    int num_threads;
    double timeParallelInit, timeParallelEnd;
    double* timeThreadsInit, * timeThreadsEnd;
    double* timeForLoopInit, * timeForLoopEnd;
    double* timeCriticalInit, * timeCriticalEnd;
    double* timeBarrierInit, * timeBarrierEnd;
    double slowestThreadTime = 0.0;
    double slowestBarrierTime = 0.0;
    double slowestCriticalTime = 0.0;

    cout << "------------------------------------" << endl;

    // Secuencial
    timeInitSecuential = omp_get_wtime();
    for (int i = 1; i < VectorLength; i++) {
        x[i] = y[i - 1] * 2;
        y[i] = y[i] + i;
    }
    timeEndSecuential = omp_get_wtime();



    // Parallel
    timeParallelInit = omp_get_wtime();
    #pragma omp parallel num_threads(ThreadAmount)
    {
        #pragma omp master
        {
            num_threads = omp_get_num_threads();
            timeThreadsInit = new double[num_threads];
            timeThreadsEnd = new double[num_threads];
            timeBarrierInit = new double[num_threads];
            timeBarrierEnd = new double[num_threads];
			timeForLoopInit = new double[num_threads];
			timeForLoopEnd = new double[num_threads];
			timeCriticalInit = new double[num_threads];
			timeCriticalEnd = new double[num_threads];
        }

        #pragma omp barrier

        int thread_number = omp_get_thread_num();

        timeThreadsInit[thread_number] = omp_get_wtime();
        timeForLoopInit[thread_number] = omp_get_wtime();

        #pragma omp for nowait //Critical section - each thread executes its own for loop
		for (int i = 1; i < VectorLength; i++) {
            x[i] = y[i - 1] * 2;
            y[i] = y[i] + i;
        }

        timeForLoopEnd[thread_number] = omp_get_wtime();
        timeBarrierInit[thread_number] = omp_get_wtime();

        #pragma omp barrier

        timeBarrierEnd[thread_number] = omp_get_wtime();

        timeCriticalInit[thread_number] = omp_get_wtime();
        #pragma omp critical
        {
        }
        timeCriticalEnd[thread_number] = omp_get_wtime();

        timeThreadsEnd[thread_number] = omp_get_wtime();
    }
    timeParallelEnd = omp_get_wtime();

    for (int i = 0; i < num_threads; i++)
    {
        cout << "Thread " << i << " Time in section: " << (timeThreadsEnd[i] - timeThreadsInit[i]) << " seconds" << endl;
        cout << "Thread " << i << " Time in barrier: " << (timeBarrierEnd[i] - timeBarrierInit[i]) << " seconds" << endl;
        cout << "Thread " << i << " Time in loop section: " << (timeForLoopEnd[i] - timeForLoopInit[i]) << " seconds" << endl;
        cout << "Thread " << i << " Time in critical section: " << (timeCriticalEnd[i] - timeCriticalInit[i]) << " seconds" << endl;
    }


    // Overhead
    for (int i = 0; i < num_threads; i++)
    {
        double threadTime = timeForLoopEnd[i] - timeForLoopInit[i];
        double barrierTime = timeBarrierEnd[i] - timeBarrierInit[i];
        double criticalTime = timeCriticalEnd[i] - timeCriticalInit[i];

        if (threadTime > slowestThreadTime) slowestThreadTime = threadTime;
        if (barrierTime > slowestBarrierTime) slowestBarrierTime = barrierTime;
        if (criticalTime > slowestCriticalTime) slowestCriticalTime = criticalTime;
    }

    double totalParallelTime = timeParallelEnd - timeParallelInit;
	double totalSecuentialTime = timeEndSecuential - timeInitSecuential;
    double overhead = totalParallelTime - slowestThreadTime - slowestBarrierTime - slowestCriticalTime;


    cout << "--------------RESULTS--------------" << endl;
    cout << "Secuential Time: " << totalSecuentialTime << " seconds" << endl;
    cout << "Parallel Time: " << totalParallelTime << " seconds" << endl;
    cout << "-----------------------------------" << endl;
    cout << "Slowest Thread Time (Computation Time): " << slowestThreadTime << " seconds" << endl;
    cout << "Slowest Barrier Time (Synchronization Time): " << slowestBarrierTime << " seconds" << endl;
    cout << "Estimated parallel region creation/destruction overhead (" << num_threads << " threads): " << overhead << " seconds" << endl;
    cout << "Critical Section Time: " << slowestCriticalTime << " seconds" << endl;
    cout << "-----------------------------------" << endl;



	// Clean up memory
    delete[] timeThreadsInit;
    delete[] timeThreadsEnd;
    delete[] timeBarrierInit;
    delete[] timeBarrierEnd;
	delete[] timeForLoopInit;
	delete[] timeForLoopEnd;
	delete[] timeCriticalInit;
	delete[] timeCriticalEnd;
}