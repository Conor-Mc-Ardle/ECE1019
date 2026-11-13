#include <iostream>
#include <string>

std::string repeatString(const std::string& s, unsigned int n) {
    std::string result;
    result.reserve(s.size() * n);

    for (unsigned int i=0; i < n; i++) {
        result += s;
    }

    return result;
}

int main() {
    std::string s1 = "hello!";
    std::cout << repeatString(s1, 3) << std::endl;
    return 0;
}