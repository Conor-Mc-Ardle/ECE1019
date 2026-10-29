#include <string.h>

void reverseString(char *text) {
    char *start = text;
    char *end = text + strlen(text);

    if (end == start)
    return;

    end--;

    while (start < end) {
        char a = *start;
        *start = *end;
        *end = a;

        start++;
        end--;
    }
}

