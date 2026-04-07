#include <math.h>
#include "methods.h"

static double f(double x) {
    return sqrt(1.0 - x * x);
}

double run_trapezoid(double start_x, double end_x, int intervals) {
    double width = (end_x - start_x) / intervals;
    double area = 0.0;

    for (int i = 0; i < intervals; i++) {
        double x1 = start_x + i * width;
        double x2 = x1 + width;
        area += (f(x1) + f(x2)) * width / 2.0;
    }

    return area;
}