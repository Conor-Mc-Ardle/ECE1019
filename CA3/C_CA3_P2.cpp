#include <math.h>
#include <stdio.h>

double arrayRMS(const double arr[], int n);

void sineRMS(double v_pp, double dc_offset) {
    double samples[20];
    double v_peak = v_pp / 2;

    for (int i = 0; i < 20; i++) {
        samples[i] = dc_offset + v_peak *sin(2 * M_PI * i / 20);
    }

    double rmsCalc = arrayRMS( samples, 20);
    double rmsTheory = sqrt(dc_offset * dc_offset + (v_peak * v_peak) / 2);

    printf("V_pp = %fV, dc_offset = %fV\n", v_pp, dc_offset);
    printf("RMS from samples = %fV\n", rmsCalc);
    printf("RMS using formula = %fV\n", rmsTheory);
}

int main() {
    sineRMS(2,0);
}