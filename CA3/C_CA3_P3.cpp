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
        if (c >= 'A' && c <= 'Z') {
            hasupper = 1;
        }
        if (c >= '0' && c <= '9') {
            hasnumber = 1;
        }
        if (()) {
            hasspecial = 1;
        }
    }
}