#include <stdio.h>

void sensorAverages(int m, int n, const double readings[m][n], double averages[m]) {
    for (int i = 0; i < m; i++) {
        double sum = 0;
        for (int j = 0; j < n; j++)
        sum = sum + readings[i][j];

        averages[i] = sum / n;
    }
}