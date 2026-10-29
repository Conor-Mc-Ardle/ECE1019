#include <stdio.h> 

void columnmaxima(int m, int n, const double readings [m][n], double maxima[n]) {
    for (int j = 0; j < n; j++) {
        maxima[j] = readings[0][j];
    }
    for (int i = 1; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (readings[i][j] > maxima[j]) {
                maxima[j] = readings[i][j];
            }
        
        }
    }
}

void testcolumnmaxima() {
    double readings[3][4] = {
        {1.5, -2, -7.5, 4},
        {3, -1, -3, 4},
        {2, -5, -9, 4}
    };
    double maxima[4];

    columnmaxima(3, 4, readings, maxima);

    printf("Column maxima:\n");
    for (int j = 0; j < 4; j++) {
        printf("Column %d: %.2f\n", j, maxima[j]);
    }
}

int main() {
    testcolumnmaxima();
}