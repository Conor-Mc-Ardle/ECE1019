int strong_password(const char *password) {
    if (!password) {
        return 0;
    }

    int lenght = 0;
    int haslower = 0;

    for (const char *p = password; *p != '\0'; p++) {
        unsigned char c = (unsigned char)*p;
        lenght++;

        if (c >= 'a' && c <= 'z') {
            haslower = 1;
        }
    }
}