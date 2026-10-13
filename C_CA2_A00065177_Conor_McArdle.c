#include <stdio.h>
#include <math.h>

double voltage_calc (double R, double L, double C, double f) {
    double B = (2*M_PI*f*C) - (1/(2*M_PI*f*L));
    double sqrt_btm = sqrt(1 + R*R*B*B);
    double V = 1/(sqrt_btm);
    return V;
}

double median_3 (double A, double B, double C) {
    if ((A >= B && A <= C) || (A <= B && A >= C)) {
        return A;
    }
    else if ((B >= A && B <= C) || (B <= A && B >= C)) {
        return B;
    }
    else {
        return C;
    }
}

unsigned int event_counter () {
    static unsigned int ecount;
    ecount++;
    return ecount;
}

unsigned int sensor_scale (double Vin) {
    double scale = round(43.48*Vin - 21.74);
    if (2.8 >= Vin && Vin >= 0.5) {
        return(scale);
    }
    else if (Vin > 2.8) {
        return(100);
    }
    else {
        return(0);
    }
}

int main () {
    double test = voltage_calc(200, 1.0e-6, 3.0e-6, 100e3);
    printf("Answer %.6f\n", test);

    double test2 = median_3(4,-6,-8);
    printf("Answer %.6f\n", test2);

    for (int i = 0; i < 5; i++) {
        printf("%u ", event_counter());
    }

    unsigned int test3 = sensor_scale(6.4);
    printf("\nAnswer: %u%%", test3);

}