#include <stdio.h>
#include <math.h>


double arrayRMS(const double arr[], int n) {

    if (n <= 0) {
        return 0.0;
    }
    double Sum = 0;
    for (int i = 0; i < n; i++) {
        Sum = Sum + (arr[i] * arr[i]);
    }
    return sqrt(Sum / n);
}

void testArrayRMS() {
    double values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    double rms = arrayRMS(values + 5, 5);

    printf("RMS of the last 5 elements = %f\n", rms);
}

int main() {
    testArrayRMS();
}