#include <iostream>
#include <unordered_set>
#include <vector>

int main() {
    int n;
    if (!(std::cin >> n) || n < 0) {
        std::cerr << "Enter a non-negative array size.\n";
        return 1;
    }

    std::unordered_set<int> seen;
    seen.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i) {
        int value;
        if (!(std::cin >> value)) {
            std::cerr << "Could not read array element " << i + 1 << ".\n";
            return 1;
        }
        if (seen.find(value) != seen.end()) {
            std::cout << "First duplicate: " << value << '\n';
            return 0;
        }
        seen.insert(value);
    }

    std::cout << "No duplicate found\n";
    return 0;
}
