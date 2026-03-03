#include <iostream>
#include <vector>

char str[] = "abracadabra";

int main() {
    // Subtract 1 to ignore the null terminator '\0'
    int n = sizeof(str) / sizeof(str[0]) - 1;
    std::vector<int> Z(n, 0);

    int l = 0, r = 0;

    for (int i = 1; i < n; i++) {
        if (i < r) {
            // Use the previously computed values if within the Z-box
            Z[i] = std::min(r - i, Z[i - l]);
        }

        // Naively extend the match as far as possible
        while (i + Z[i] < n && str[Z[i]] == str[i + Z[i]]) {
            Z[i]++;
        }

        // If we found a match that goes past r, update the Z-box
        if (i + Z[i] > r) {
            l = i;
            r = i + Z[i];
        }
    }

    // Print the result
    for (int i = 0; i < n; i++) {
        std::cout << Z[i] << " ";
    }

    return 0;
}