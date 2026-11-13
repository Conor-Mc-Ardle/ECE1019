#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include "GeoDraw.h"


std::string repeatString(const std::string& s, unsigned int n) {
    std::string result;
    result.reserve(s.size() * n);

    for (unsigned int i=0; i < n; i++) {
        result += s;
    }

    return result;
}

void shuffle(std::string& s) {
    const std::size_t len = s.size();

    for (std::size_t i = 0; i < 3 * len; i++) {
        std::size_t a = std::rand() % len;
        std::size_t b = std::rand() % len;

        char temp = s[a];
        s[a] = s[b];
        s[b] = temp;
    }
}

std::string compress(const std::string& s) {
    std::string result;
    std::size_t i = 0;

    while (i < s.size()) {
        std::size_t j = i;
        while (j < s.size() && s[j] == s[i]) {
            j++;
        }

        result += s[i];
        std::size_t count = j - i;
        if (count > 1) {
            result += std::to_string(count);
        }

        i = j;
    }

    return result;
}

class SignalSample{
private: 
    double time;
    double value;

public:
    SignalSample() : time(0.0),value(0.0) {}

    SignalSample(double t, double v) : time(t), value(v) {}

    double getTime() const {
        return time;
    }
    double getValue() const{
        return value;
    }

    void setValue(double v) {value = v;}

    bool operator<(const SignalSample& rhs) const {
        return value < rhs.value;
    }

    void operator*=(double factor) {
        value *= factor;
    }

    SignalSample operator+(const SignalSample& rhs) const {
        if (std::fabs(time - rhs.time) > 1e-6) {
            return SignalSample(-1.0, 0.0);
        }

        return SignalSample(time, value + rhs.value);  
    }
};

void testSignalSample() {
    SignalSample sample(0.5, 1.2);

    SignalSample* p = &sample;
    p->setValue(3.3);

    const SignalSample& ref = sample;
    std::cout << "time = " << ref.getTime() << "s, " << "value = " << ref.getValue() << "V" << std::endl;
}

void printSample(const char* label, const SignalSample& s) {
    std::cout << label << ": time = " << s.getTime() << "s, value = " << s.getValue() << "V" << std::endl;
}

void SigSampletestcases() {
    SignalSample a(0.001, 1.5);
    SignalSample b(0.001, 2);
    SignalSample c(0.001002, 4);
    SignalSample d(0.0010005, 0.5);

    std::cout << std::boolalpha;
    std::cout << "a < b: " << (a < b) << std::endl;
    std::cout << "b < a: " << (b < a) << std::endl;

    printSample("a + b", a + b);
    printSample("a + d", a + d);
    printSample("a + c", a + c);
    printSample("a (unchanged)", a);
    a *= 2;
    printSample("a after *= 2", a);
}

const int NUM_SAMPLES = 501;
const double SIGNAL_PI = std::acos(-1);
enum SignalType {SINE, SQUARE, TRIANGLE};
class Signal {
    private:
    std::string label;
    double duration;
    SignalSample samples[NUM_SAMPLES];

    double timeat(int i) const {return duration * i / (NUM_SAMPLES - 1);}

    public:
    Signal(const std::string& label, double duration) : label(label), duration(duration) {
        for (int i=0; i < NUM_SAMPLES; i++) {
            samples[i] = SignalSample(timeat(i), 0);
        }
    }

    Signal(const std::string& label, SignalType type, double frequency, double duration) : label(label), duration(duration) {
        for (int i=0; i < NUM_SAMPLES; i++) {
            double t = timeat(i);
            double s = std::sin(2 * SIGNAL_PI * frequency * t);
            double v = (type == SINE) ? s : (type == SQUARE) ? (s >= 0 ? 1 : -1) : (2 / SIGNAL_PI) * std::asin(s);
            samples[i] = SignalSample(t, v);
        }
    }

    const SignalSample& getSample(int index) const {return samples[index];}
    double getduration() const {return duration;}
    
    void operator*=(double factor) {
        for (int i = 0; i < NUM_SAMPLES; i++) {
            samples[i] *= factor;
        }

    }

    const SignalSample& findPeak() const {
        int peakindex = 0;

        for (int i = 1; i < NUM_SAMPLES; i++) {
            if (std::fabs(samples[i].getValue()) > std::fabs(samples[peakindex].getValue())) {
                peakindex = i;
            }
        }
        return samples[peakindex];
    }

    Signal operator+(const Signal& rhs) const {
        Signal result(label + " + " + rhs.label, duration);

        for (int i = 0; i < NUM_SAMPLES; i++) {
            result.samples[i] = samples[i] + rhs.samples[i];
        }
        return result;
    }

    std::string tostring() const {
        return label + " (" + std::to_string(NUM_SAMPLES) + " samples)";
    }

    void draw(const Color& colour, unsigned int posintsize, double ymin, double ymax) const {
        double left = 75;
        double right = gd_getCanvasSizeX() - 30;
        double top = 40;
        double bottom = gd_getCanvasSizeY() - 65;

        gd_setPenColor(BLACK);
        gd_setPenWidth(2);

        gd_line(left, top, left, bottom);
        gd_line(left, bottom, right, bottom);

        gd_setPenWidth(1);
        gd_setTextColor(BLACK);
        gd_setTextSize(12);

        for (int i = 0; i <= 4; i++) {
            double x = left + (right - left) * i / 4;
            double t = duration * i / 4;

            gd_line(x, bottom, x, bottom + 5);
            gd_setTextAlignment(CENTER);
            gd_text(gd_to_string(t), x, bottom + 20);

            double y = bottom - (bottom - top) * i / 4;
            double v = ymin + (ymax - ymin) * i / 4;

            gd_line(left - 5, y, left, y);
            gd_setTextAlignment(RIGHT);
            gd_text(gd_to_string(v), left - 10, y + 5);
        }

        gd_setTextAlignment(CENTER);
        gd_text("Time (s)", (left + right) / 2, bottom + 45);
        gd_setTextAlignment(LEFT);
        gd_text("Signal value", left, 20);

        gd_setPenColor(colour);
        gd_setPenWidth(posintsize);

        for (int i = 0; i < NUM_SAMPLES; i++) {
            double x = left + (samples[i].getTime() / duration) * (right - left);
            double y = bottom - ((samples[i].getValue() - ymin) / (ymax - ymin)) * (bottom - top);

            gd_point(x, y);
        }
    }
};

bool nearly(double a, double b) {return std::fabs(a - b) < 1e-9;}

void checksigtype(const char* name, bool ok) {
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << std::endl;
}

void sigtypetestcase() {
    Signal zero("zero", 2.0);
    Signal sine("sine", SINE, 1, 1);
    Signal square("square", SQUARE, 1, 1);
    Signal tri("triangle", TRIANGLE, 1, 1);

    checksigtype("zero value", nearly(zero.getSample(250).getValue(), 0));
    checksigtype("sine peak", nearly(sine.getSample(125).getValue(), 1));
    checksigtype("square high", nearly(square.getSample(125).getValue(), 1));
    checksigtype("triangle peak", nearly(tri.getSample(125).getValue(), 1));
    checksigtype("tostring", sine.tostring() == "sine (501 samples)");
}

void signaloperatortest() {
    Signal sine("sine", SINE, 1, 1);
    Signal square("square", SQUARE, 1, 1);

    sine *= 2;
    checksigtype("signal scaling", nearly(sine.getSample(125).getValue(), 2));

    const SignalSample& peak = sine.findPeak();
    checksigtype("peak search", nearly(std::fabs(peak.getValue()), 2));

    Signal combined = sine + square;
    checksigtype("signal addition", nearly(combined.getSample(125).getValue(), 3));

    checksigtype("additional label", combined.tostring() == "sine + square (501 samples)");
}

void signaldrawtest() {
    Signal sine("Sine 1 Hz", SINE, 1, 1);
    Signal triangle("Triangle 2 Hz", TRIANGLE, 2, 1);

    sine *= 0.75;

    Signal combined = sine + triangle;

    gd_resetCanvasSize(800, 600);

    combined.draw(BLUE, 2, -2, 2);

    const SignalSample& peak = combined.findPeak();

    double left = 75;
    double right = gd_getCanvasSizeX() - 30;
    double top = 40;
    double bottom = gd_getCanvasSizeY() -65;

    double peakX = left + (peak.getTime() / combined.getduration()) * (right - left);
    double peakY = bottom - ((peak.getValue() - (-2)) / 4) * (bottom - top);

    gd_setPenColor(RED);
    gd_setPenWidth(3);
    gd_circle(peakX, peakY, 9);

    gd_setTextColor(RED);
    gd_setTextSize(14);
    gd_setTextAlignment(LEFT);

    gd_text("Peak: " + gd_to_string(peak.getValue()) + "V", peakX + 12, peakY - 10);

    gd_setTextColor(BLACK);
    gd_setTextSize(18);
    gd_setTextAlignment(CENTER);

    gd_text("Scale Sine + Triangle Singal", 400, 30);
    gd_save("signal_plot.html");
}

void fouriersquaredemo() {
    const double f0 = 2;
    const double duration = 1;
    const int numharmonics = 10;

    Signal exact("Square", SQUARE, f0, duration);
    Signal approx("Approximation", duration);

    gd_resetCanvasSize(800, 600);

    for (int k = 0; k < numharmonics; k++) {
        int n = 2 * k + 1;

        Signal harmonic("h" + std::to_string(n), SINE, n * f0, duration);
        harmonic *= 4 / (SIGNAL_PI * n);
        approx = approx + harmonic;

        gd_clear();

        exact.draw(RED, 2, -1.5, 1.5);
        approx.draw(BLUE, 3, -1.5, 1.5);

        gd_setTextColor(BLACK);
        gd_setTextSize(18);
        gd_setTextAlignment(CENTER);
        gd_text("Square wave: " + std::to_string(k + 1) + " harmonics(s) included", 400 ,30);

        gd_setTextSize(14);
        gd_setTextAlignment(RIGHT);
        gd_setTextColor(RED);
        gd_text("Exact square", 770, 20);
        gd_setTextColor(BLUE);
        gd_text("Fourier sum", 770 ,40);

        gd_pause(500);
    }

    gd_save("squarefourier.html");
}
int main() {
    std::string s1 = "hello!";
    std::cout << repeatString(s1, 3) << std::endl;

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::string s2 = "abcdefghijklmnop";
    shuffle(s2);
    std::cout << s2 << std::endl;

    std::cout << compress("aaabbcccccaagggggggggg") << std::endl;
    std::cout << compress("ZZzzzzBcccd") << std::endl;
    std::cout << compress("abcd") << std::endl;

    testSignalSample();

    SigSampletestcases();

    sigtypetestcase();

    signaloperatortest();

    signaldrawtest();

    fouriersquaredemo();
    return 0;
}