# Open Multi-Processing in C++

## 1-a) Parallelization using OpenMP

The vector-processing loop is parallelized using the OpenMP `parallel` and `for` directives. The number of threads and the vector lenght are specified by the user.

## 1-b) Measuring the overhead introduced by OpenMP constructs

### b.a) Minimum overhead of creating and destroying a parallel region

To estimate the minimum overhead introduced by creating and destroying an OpenMP parallel region, we subtract the slowest thread's execution time and the measured barrier time from the total parallel execution time.

\[
T_{overhead} = T_{parallel} - T_{slowest\ thread} - T_{barrier}
\]

In the code:

```cpp
double overhead = (timeParalelEnd - timeParallelInit)
                - slowestThreadTime
                - slowestBarrierTime;
```

The experiment is repeated with different numbers of threads (`T`). For each thread count, we perform several measurements and take the minimum result.

*Note: This provides an estimate of the remaining OpenMP overhead, since it can also include other runtime and synchronization costs.*

### b.b) Cost of a synchronization barrier

To be completed.

### b.c) Cost of entering and exiting a critical section

To be completed.