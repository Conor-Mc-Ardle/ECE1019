#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "GeoDraw.h"
using namespace std;

struct Circle2D {
    double x;
    double y;
    double radius;
};

bool operator>(const Circle2D& a, const Circle2D& b) {
    return (a.x * a.x + a.y * a.y) > (b.x * b.x + b.y * b.y);
}

template <typename T>
void insertionsort(vector<T>& a) {
    for (size_t i = 1; i < a.size(); i++) {
        T tmp = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > tmp) {
            a[j + 1] = a[j];
            j--;
        }
        a[j+1] = tmp;
    }
}

const double CANVAS = 600;
const double middle = CANVAS / 2;
const double scale = 2.2;

void rankcolour(size_t index, size_t total, double& r, double& g, double& b) {
    double t = (total > 1) ? double(index) / double(total - 1) : 0;
    r = t;
    g = 0;
    b = 1 - t;
}

void startDrawing() {
    gd_resetCanvasSize(600, 600);
    gd_setCanvasColor(WHITE);
    gd_clear();
}

void axesandtitle(const string& title) {
    gd_setPenColor(LIGHT_GRAY);
    gd_setPenWidth(1);
    gd_line(0, middle, CANVAS, middle);
    gd_line(middle, 0, middle, middle);

    gd_setTextColor(BLACK);
    gd_setTextSize(16);
    gd_setTextAlignment(CENTER);
    gd_text(title, middle, 25);
}

void drawlegend(size_t total) {
    gd_setPenWidth(10);
    const int steps = 50;
    for (int k = 0; k < steps; k++) {
        double r, g, b;
        rankcolour(k, steps, r, g, b);
        gd_setPenColor(r, g, b);
        gd_line(150 + k * 6, 565, 150 + (k + 1) * 6, 565);
    }
    gd_setTextSize(14);
    gd_setTextColor(BLACK);
    gd_setTextAlignment(CENTER);
    gd_text("vector index 0", 150, 590);
    gd_text("vector index " + gd_to_string(int(total)-1), 450, 590);
}

void drawcircles(const vector<Circle2D>& v) {
    gd_setPenWidth(2);
    for (size_t i = 0; i < v.size(); i++) {
        double r, g, b;
        rankcolour(i, v.size(), r, g, b);
        gd_setPenColor(r, g, b);
        gd_circle(middle + v[i].x * scale,
                  middle + v[i].y * scale,
                  v[i].radius * scale);
    }
}

void circleSortDemo() {
srand(time(NULL));

    vector<Circle2D> circles;
    for (int i = 0; i < 100; i++) {
        double x = rand() / (double)RAND_MAX * 200 - 100;   // -100 to 100
        double y = rand() / (double)RAND_MAX * 200 - 100;   // -100 to 100
        double r = rand() / (double)RAND_MAX * 6 + 2;       // 2 to 8
        circles.push_back({x, y, r});
    }

    startDrawing();
    axesandtitle("Before sorting (colour = position in vector)");
    drawcircles(circles);
    drawlegend(circles.size());
    gd_save("circles_before.html");

    insertionsort(circles);

    startDrawing();
    axesandtitle("After sorting (colour = position in vector)");
    drawcircles(circles);
    drawlegend(circles.size());
    gd_save("circles_after.html");

}

    int main() {
        srand(time(NULL));
        circleSortDemo();
    }