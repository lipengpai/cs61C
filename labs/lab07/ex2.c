#include "ex2.h"

double dotp_naive(double* x, double* y, int arr_size) {
    double global_sum = 0.0;
    for (int i = 0; i < arr_size; i++)
        global_sum += x[i] * y[i];
    return global_sum;
}

// Critical Keyword
double dotp_critical(double* x, double* y, int arr_size) {
    double global_sum = 0.0;
    const int Num_Threads = 100;
    double sum[Num_Threads];
    for(int i=0;i<Num_Threads;i++) sum[i] = 0;
    omp_set_num_threads(arr_size);
    // TODO: Implement this function
#pragma omp parallel
    {
        int id = omp_get_thread_num();
        for(int i=id;i<arr_size;i+=Num_Threads){
            sum[id] += x[i] * y[i];
        }
#pragma omp critical
        global_sum += sum[id];
    }
    // Use the critical keyword here!
    return global_sum;
}

// Reduction Keyword
double dotp_reduction(double* x, double* y, int arr_size) {
    double global_sum = 0.0;
    // TODO: Implement this function
    // Use the reduction keyword here!
    return global_sum;
}

// Manual Reduction
double dotp_manual_reduction(double* x, double* y, int arr_size) {
    double global_sum = 0.0;
    // TODO: Implement this function
    // Do NOT use the `reduction` directive here!
    return global_sum;
}
