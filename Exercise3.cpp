#include "Exercise3.h"

void Exercise3::Start()
{
    unsigned int threadAmount;
    long long trapezoidAmount;
    cout << "insert thread amount" << endl;
    cin >> threadAmount;
    cout << "insert trapezoid amount" << endl;
    cin >> trapezoidAmount;

    double a = 0.0;
    double b = 1.0;
    double h = (b - a) / trapezoidAmount;

    double fa = 4.0 / (1.0 + a * a);
    double fb = 4.0 / (1.0 + b * b);

    double piSecuential, piParallel;
    double sumSecuencial = 0.0, sumParallel = 0.0;

    int total_thread_amount;
    double timeInitSecuential, timeEndSecuential;
    double timeInitParallel, timeEndParallel;
    double* timeInitForLoop, * timeEndForLoop;
    double slowestThreadTime = 0.0;


    // Secuencial
    timeInitSecuential = omp_get_wtime();
    for (int i = 1; i < trapezoidAmount; i++) {
        double x = a + i * h;
        sumSecuencial += 4.0 / (1.0 + x * x);
    }
    piSecuential = h * (0.5 * (fa + fb) + sumSecuencial);
    timeEndSecuential = omp_get_wtime();


    // Parallel
    timeInitParallel = omp_get_wtime();
    piParallel = 0.0;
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
        #pragma omp for reduction(+:sumParallel)
        for (int i = 1; i < trapezoidAmount; i++) {
            double x = a + i * h;
            sumParallel += 4.0 / (1.0 + x * x);
        }
        timeEndForLoop[current_thread_number] = omp_get_wtime();

        #pragma omp master
        {
            piParallel = h * (0.5 * (fa + fb) + sumParallel);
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
    printf("Thread Amount: %u, Trapezoids: %lld\n", threadAmount, trapezoidAmount);
    printf("Pi (Secuential): %f\n", piSecuential);
    printf("Pi (Parallel): %f\n", piParallel);
    cout << "-----------------------------------" << endl;
    printf("Secuential Time: %f seconds\n", timeEndSecuential - timeInitSecuential);
    printf("Parallel Time: %f seconds\n", timeEndParallel - timeInitParallel);
    printf("For loop average time: %f seconds\n", slowestThreadTime);
    printf("Overhead Time: %f seconds\n", (timeEndParallel - timeInitParallel) - slowestThreadTime);


    // Clean up memory
    delete[] timeInitForLoop;
    delete[] timeEndForLoop;
}
