#include <iostream>
#include <string>
using namespace std;

class Lecturer {
    private:
        static const int max_modules = 10;

        string name;
        string office;
        string* modules;
        int moduleCount;

    public:
        Lecturer(const string& name, const string& office)
            : name(name), office(office),
            modules(new string[max_modules]), moduleCount(0) {}


        ~Lecturer() {
            delete[] modules;
        }

        Lecturer(const Lecturer&) = delete;
        Lecturer& operator=(const Lecturer&) = delete;

        bool addmodule(const string& module) {
            if (moduleCount >= max_modules) {
                return false;
            }
            for (int i = 0; i < moduleCount; i++) {
                if (modules[i] == module) {
                    return false;
                }
            }
            modules[moduleCount++] = module;
            return true;
        }

        void print() const {
            cout << "Name: " << name << ", Office: " << office << ", Modules:";
            for (int i = 0; i < moduleCount; i++) {
                cout << " " << modules[i];
            }
            cout << endl;
        }
};

int main() {
    Lecturer martin("Martin Kenny", "S.216");
    martin.addmodule("EEN1091");
    martin.addmodule("EEN1092");
    martin.addmodule("EEN1092");
    martin.addmodule("CS1059");
    martin.print();
}