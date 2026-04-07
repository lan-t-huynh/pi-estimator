#ifndef METHODS_H
#define METHODS_H

#define NUM_WORKERS 6
#define NUM_ROUNDS 5

#define METHOD_MONTECARLO 1
#define METHOD_TRAPEZOID  2

#define MC_WORKERS 3
#define TRAP_WORKERS 3

#define MC_BATCH_SIZE 200000
#define TRAP_INTERVALS 60000

typedef struct {
    int command;        // 1 = run batch, 0 = stop
    int worker_id;
    int round;
    int method_type;
    int work_units;     // trials for Monte Carlo, intervals for trapezoid
    double start_x;     // used by trapezoid workers
    double end_x;       // used by trapezoid workers
} job_t;

typedef struct {
    int worker_id;
    int round;
    int method_type;
    int work_units;
    int inside;         // used by Monte Carlo workers
    double partial_sum; // used by trapezoid workers
} result_t;

int run_monte_carlo(int trials);
double run_trapezoid(double start_x, double end_x, int intervals);

#endif