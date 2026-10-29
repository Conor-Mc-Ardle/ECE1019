#include <stdio.h>

void sensorAverages(int m, int n, const double readings[m][n], double averages[m]) {
    for (int i = 0; i < m; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++)
        sum = sum + readings[i][j];

        averages[i] = sum / n;
    }
}

void sensoraverage_test() {
    double readings[3][4] = {
        {20, 21, 22, 23},
        {15.5, 16.5, 14.5, 15.5},
        {30, 30, 30, 30}};
    
    double averages[3];

    sensorAverages(3, 4, readings, averages);

    printf("Sensor averages:\n");

    for (int i = 0; i < 3; i++) {
        printf("Sensor %d: %.2f\n", i, averages[i]);
    }
}

int main() {
    sensoraverage_test();
}

