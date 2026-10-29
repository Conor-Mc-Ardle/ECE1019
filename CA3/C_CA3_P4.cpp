#include <stdio.h>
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

int main() {
    char test[] = "abcdefg";
    reverseString(test);
    printf("Reversed Test is: %s\n", test);
}
