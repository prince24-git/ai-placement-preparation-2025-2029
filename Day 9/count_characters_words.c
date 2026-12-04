#include <stdio.h>

static int is_whitespace(int ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\f' || ch == '\v';
}

int main(void) {
    unsigned long long characters = 0;
    unsigned long long words = 0;
    int in_word = 0;
    int ch;

    printf("Enter a line: ");
    while ((ch = getchar()) != EOF && ch != '\n' && ch != '\r') {
        characters++;
        if (is_whitespace(ch)) {
            in_word = 0;
        } else if (!in_word) {
            words++;
            in_word = 1;
        }
    }

    printf("Characters: %llu\n", characters);
    printf("Words: %llu\n", words);
    return 0;
}
