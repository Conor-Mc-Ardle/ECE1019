#include <iostream>
using namespace std;

void superBubbleSort(double* a, int N) {
    int left = 0, right = N - 1;
    while (left < right) {
        bool swapped = false;

        for (int j = left; j < right; j++) {
            if (a[j] > a[j + 1]) {
                double tmp = a[j]; a[j]= a[j + 1]; a[j + 1] = tmp;
                swapped = true;
            }
        }
        right--;

        for (int j = right; j > left; j--) {
            if (a[j - 1] > a[j]) {
                double tmp  = a[j]; a[j] = a[j -1]; a[j -1] = tmp;
                swapped = true;
            }
        }
        left++;

        if (!swapped) break;
    }
}

void test(const char* name, double* a, int N) {
    superBubbleSort(a, N);
    bool ok = true;
    for (int i = 0; i + 1 < N; i++) {
        if (a[i] > a[i + 1]) {
            ok = false;
        }
    }
    cout << name << ": ";
    for (int i =0; i < N; i++) {
        cout << a[i] << " ";
    }
    cout << (ok ? " PASS" : " FAIL") << endl;
}

int main()
{
    double empty[1] = {0};
    double single[] = {5};
    double sorted[] = {1, 2, 3, 4, 5};
    double reversed[] = {5, 4, 3, 2, 1};
    double repeated[] = {3, 1, 3, 2, 1, 3};
    double random[] = {4.1, 3.0, 8.7, 2.0, 9.2, 3.9, 1.4, 6.2};

    test("empty   ", empty, 0);
    test("single  ", single, 1);
    test("sorted  ", sorted, 5);
    test("reversed", reversed, 5);
    test("repeated", repeated, 6);
    test("random  ", random, 8);
}