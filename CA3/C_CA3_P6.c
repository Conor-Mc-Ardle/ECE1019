#include <stdio.h>
#include <string.h>

typedef struct {
    char name[20];
    double value;
    double uncertainty;
} measurement;

void printmeasurement(const measurement *m) {
    printf("%s = %.3f +/- %.3f\n", m->name, m->value, m->uncertainty);
}

void testprintmeasurement() {
    measurement voltage = {"Voltage", 3.3, 0.01};
    printmeasurement(&voltage);
}

int main() {
    testprintmeasurement();
}