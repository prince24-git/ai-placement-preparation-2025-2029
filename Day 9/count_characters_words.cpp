#include <iostream>

static bool isWhitespace(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\f' || ch == '\v';
}

int main() {
    unsigned long long characters = 0;
    unsigned long long words = 0;
    bool inWord = false;
    char ch;

    std::cout << "Enter a line: ";
    while (std::cin.get(ch) && ch != '\n' && ch != '\r') {
        characters++;
        if (isWhitespace(ch)) {
            inWord = false;
        } else if (!inWord) {
            words++;
            inWord = true;
        }
    }

    std::cout << "Characters: " << characters << '\n';
    std::cout << "Words: " << words << '\n';
    return 0;
}
