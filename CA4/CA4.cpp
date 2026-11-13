#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>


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
    return 0;
}