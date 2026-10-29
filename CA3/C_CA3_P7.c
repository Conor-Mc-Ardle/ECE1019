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
    
}