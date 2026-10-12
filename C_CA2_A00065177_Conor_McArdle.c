#include <stdio.h>
#include <math.h>

double voltage_calc (double R, double L, double C, double f) {
    double B = (2*M_PI*f*C) - (1/(2*M_PI*f*L));
    double sqrt_btm = sqrt(1 + R*R*B*B);
    double V = 1/(sqrt_btm);
    return V;
}

int main () {
    double test = voltage_calc(200, 1.0e-6, 3.0e-6, 100e3);
    printf("Answer %.6f", test);
}