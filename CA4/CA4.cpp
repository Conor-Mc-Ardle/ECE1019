#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>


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

int main() {
    std::string s1 = "hello!";
    std::cout << repeatString(s1, 3) << std::endl;

    std::srand(static_cast<unsigned>(std::time(nullptr)));

    std::string s2 = "abcdefghijklmnop";
    shuffle(s2);
    std::cout << s2 << std::endl;
    return 0;
}