#include <math.h>
#include <stdio.h>


void sineRMS(double v_pp, double dc_offset) {
    double samples[20];
    double v_peak = v_pp / 2;

    for (int i = 0; i < 20; i++) {
        samples[i] = dc_offset + v_peak *sin(2 * M_PI * i / 20);
    }

    
}