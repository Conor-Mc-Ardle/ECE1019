#include <stdio.h>

int strong_password(const char *password) {
    if (!password) {
        return 0;
    }

    int lenght = 0;
    int haslower = 0;
    int hasupper = 0;
    int hasnumber = 0;
    int hasspecial = 0;

    for (const char *p = password; *p != '\0'; p++) {
        unsigned char c = (unsigned char)*p;
        lenght++;

        if (c >= 'a' && c <= 'z') {
            haslower = 1;
        }
        else if (c >= 'A' && c <= 'Z') {
            hasupper = 1;
        }
        else if (c >= '0' && c <= '9') {
            hasnumber = 1;
        }
        else if ((c >= '!' && c <= '/') ||
            (c >= ':' && c <= '@') ||
            (c >= '[' && c <= '`') ||
            (c >= '{' && c <= '~')) {
            hasspecial = 1;
        }
    
    }
    if (lenght >= 8 && haslower && hasupper && hasnumber && hasspecial) {
        printf("Strong Password\n");
        return 1;
    }
    else {
        printf("Weak Password\n");
        return 0;
    }
}

int main() {
    strong_password("Password1!");
    strong_password("Pass1!");
    strong_password("password1!");
}