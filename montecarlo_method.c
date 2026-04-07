#include <stdlib.h>
#include "methods.h"

int run_monte_carlo(int trials) {
    int inside = 0;

    for (int i = 0; i < trials; i++) {
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;

        if (x * x + y * y <= 1.0) {
            inside++;
        }
    }

    return inside;
}