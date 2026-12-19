#include "Exercise3.h"

void Exercise3::Start()
{
    unsigned int threadAmount;
    long long intervalAmount;
    cout << "insert thread amount" << endl;
    cin >> threadAmount;
    cout << "insert interval amount" << endl;
    cin >> intervalAmount;

    double a = 0.0;
    double b = 1.0;
    double h = (b - a) / intervalAmount;

    // Trapezoidal rule: pi ≈ h * (0.5 * (f(a) + f(b)) + sum of the interior points)
    double fa = 4.0 / (1.0 + a * a);
    double fb = 4.0 / (1.0 + b * b);

    
    // Secuencial
    double sum = 0.0;
    for (int i = 1; i < intervalAmount; i++) {
        double x = a + i * h;
        sum += 4.0 / (1.0 + x * x);
    }
    double piSecuential = h * (0.5 * (fa + fb) + sum);


    // Paralel
    double sumParallel = 0.0;
    #pragma omp parallel num_threads(threadAmount)
    {
        #pragma omp for reduction(+:sumParallel)
        for (int i = 1; i < intervalAmount; i++) {
            double x = a + i * h;
            sumParallel += 4.0 / (1.0 + x * x);
        }
    }
    double piParallel = h * (0.5 * (fa + fb) + sumParallel);


    cout << "--------------RESULTS--------------" << endl;
    printf("Pi (Secuential): %f\n", piSecuential);  
    printf("Pi (Parallel): %f\n", piParallel);
    cout << "-----------------------------------" << endl;
}
