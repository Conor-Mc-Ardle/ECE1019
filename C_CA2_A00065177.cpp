#include <stdio.h>
#include <math.h>
#include "GeoDraw.h"
#include <time.h>
#include <stdlib.h>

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

void plotSensor() {
    gd_resetCanvasSize(600, 600);
    gd_setCanvasColor(BLACK);
    gd_clear();

    gd_setPenColor(WHITE);
    gd_setPenWidth(1);
    gd_line(100, 500, 500, 500);
    gd_line(100, 100, 100, 500);

    for (int mV = 0; mV <= 3300; mV++) {
        double v = mV / 1000.0;
        unsigned int percent_v = sensor_scale(v);
        double x = 100.0 + (v / 3.3) * 400.0;
        double y = 500.0 - (percent_v / 100.0) * 400.0;
        gd_point(x, y);
    }
    gd_setTextColor(WHITE);
    gd_setTextAlignment(CENTER);
    gd_text("Sensor Transfer Characteristic", 300, 40);


    gd_setTextSize(12);
    gd_setTextAlignment(CENTER);
    gd_text("0 V", 100, 520);
    gd_text("3.3 V", 500, 520);

    gd_setTextAlignment(RIGHT);
    gd_text("0%", 90, 505);
    gd_text("100%", 90, 95);

    gd_save("sensor_plot.html");
}


void SpiralPlot(double initial_radius, double rotation_rate, double radius_factor) {
    gd_resetCanvasSize(500,500);
    gd_setCanvasColor(BLACK);
    gd_clear();

    gd_setPenColor(WHITE);
    gd_setPenWidth(2);
    gd_point(250, 250);

    gd_setTextColor(WHITE);
    gd_setTextSize(14);
    gd_setTextAlignment(CENTER);
    gd_text("Spiral Trajectory", 250, 30);

    gd_setPenColor(RED);
    for (int i = 0; i < 600; i++) {
        double theta = 2 * PI * i / 100;
        double r = initial_radius * pow(radius_factor, i/ 100.0);
        double x = 250 + r * cos(theta);
        double y = 250 + r * sin(theta);
        gd_point(x, y);
        unsigned int pause_rate = 1000 / (rotation_rate * 100);
        gd_pause(pause_rate);

    }

    gd_save("Spiral_Plot.html");

}

unsigned char Noisy_dSensor() {
    static unsigned char state = 0;
    static int seeded = 0;
    if (!seeded) {
        srand(time(NULL));
        seeded = 1;
    }
    
    for (int bit = 0; bit < 4; bit++) {
        if (rand() % 5 == 0) {
            state ^= (1 << bit);
        }
    }
    return state;
}

void Digital_SensorS() {
    gd_resetCanvasSize(600, 600);
    gd_setCanvasColor(BLACK);
    gd_clear();


    gd_setPenWidth(2);
    unsigned char Previous = 0;
        for (int t = 0; t < 170; t++) {
        unsigned char state = Noisy_dSensor();           
        int andValue = ((state & 0x0F) == 0x0F);        
        unsigned char all = (state & 0x0F) | (andValue << 4);

        if (t == 0) Previous = all;                  

        double x = 50 + t * 3;
        double xNext = x + 3;

        for (int k = 0; k < 5; k++) {
            if (k == 0) gd_setPenColor(CYAN);
            else if (k == 1) gd_setPenColor(YELLOW);
            else if (k == 2) gd_setPenColor(MAGENTA);
            else if (k == 3) gd_setPenColor(ORANGE);
            else gd_setPenColor(GREEN);

            double low = 80 + k * 60;
            double high = low - 30;
            double yOld = ((Previous >> k) & 1) ? high : low;
            double yNew = ((all >> k) & 1) ? high : low;

            gd_line(x, yOld, x, yNew);
            gd_line(x, yNew, xNext, yNew);   
        }

        Previous = all;
        gd_pause(50);
    }

    gd_setTextColor(WHITE);
    gd_setTextAlignment(CENTER);
    gd_text("Digital Sensor", 300, 30);
    gd_text("S0", 40, 70);
    gd_text("S1", 40, 130);
    gd_text("S2", 40, 190);
    gd_text("S3", 40, 250);
    gd_text("AND", 40, 310);

    gd_save("Digital_Noisy_Sensor.html");
}

double Parallel_LC_Frequency(double R, double L, double C, double frequency) {
    double angular_freq = 2 * PI * frequency;
    double X_L = angular_freq * C;
    double X_C = 1 / (angular_freq * L);
    double Vr = 1 / sqrt(1 + (R * R) * ((X_C - X_L) * (X_C - X_L)));
    return Vr;
}

void RLC_Plot(double C, bool PlotB, double L, double R) {
    gd_clear();

    gd_setPenColor(WHITE);
    gd_setPenWidth(1);
    gd_line(100, 500, 500, 500);
    gd_line(100, 100, 100, 500);

    if (PlotB == false) {
        gd_setPenColor(GREEN);
        gd_line(290, 100, 290, 500);
        gd_setTextAlignment(CENTER);
        gd_text("Resonant Frequency : 159.155kHz", 320, 520);
        gd_setTextColor(WHITE);
        gd_setTextSize(14);
        gd_text("RLC Plot", 250, 30);
        gd_setTextSize(12);
        gd_text("0kHz", 90, 520);
        gd_text("340kHz", 510, 520 );
    }

    gd_text("1 Vpp", 75, 100);
    gd_text("0 Vpp", 75, 500);


    gd_setPenWidth(2);
    gd_setPenColor(RED);
    for (int f = 0; f < 3400; f++) {
        double freq = f * 100;
        double Vr = Parallel_LC_Frequency(R, L, C, freq);
        gd_point(100 + freq * 400 / 340000, 500 - Vr * 400);
    }

    if (PlotB == false) {
        gd_save("RLC_Plot.html");
    }
}

void RLC_Plot_B() {
    const double C_min = 10e-12;
    const double C_max = 100e-12;
    const double scale = 50e6 / 340e3;

    gd_resetCanvasSize(600, 600);
    gd_setCanvasColor(BLACK);
    gd_clear();

    gd_setTextColor(WHITE);
    gd_setTextAlignment(CENTER);

    for (int c = 0; c < 100; c++) {
        double Cap = C_min + c * (C_max - C_min) / 99;
        RLC_Plot(Cap * scale, true, 2e-6 * scale, 1000);
        gd_setTextSize(14);
        gd_text("RLC Plot B", 300, 30);
        gd_setTextSize(12);
        gd_text("C = " + gd_to_string(Cap * 1e12, 1) + " pF", 300, 60);
        gd_text("0 MHz", 100, 520);
        gd_text("50 MHz", 500, 520);
        gd_pause(100);
    }
    gd_save("RLC_Plot_B.html");
}

void RLC_Plot_A() {
    gd_resetCanvasSize(600, 600);
    gd_setCanvasColor(BLACK);
    RLC_Plot(1e-9, false, 1e-3, 1000);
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

    plotSensor();

    SpiralPlot( 75, 1.0, 1.2);

    Digital_SensorS();

    RLC_Plot_A();

    RLC_Plot_B();
}