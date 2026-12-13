// Guess the Number (C++17, no external libraries)
// Build: g++ -std=c++17 -O2 main.cpp -o guess
#include <iostream>
#include <limits>
#include <random>

int main() {
    constexpr int kMax = 100;
    constexpr int kAttempts = 7;

    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(1, kMax);

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        const int secret = dist(rng);
        bool won = false;

        std::cout << "\nI picked a number from 1 to " << kMax
                  << ". You have " << kAttempts << " attempts.\n";

        for (int attempt = 1; attempt <= kAttempts && !won; ++attempt) {
            std::cout << "Attempt " << attempt << "/" << kAttempts << ": ";
            int guess = 0;
            if (!(std::cin >> guess)) {
                if (std::cin.eof()) return 0;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Please enter a whole number.\n";
                --attempt;  // a typo does not cost an attempt
                continue;
            }

            if (guess < secret) {
                std::cout << "Too low.\n";
            } else if (guess > secret) {
                std::cout << "Too high.\n";
            } else {
                won = true;
                std::cout << "You got it in " << attempt << " attempt(s)!\n";
            }
        }

        if (!won) std::cout << "Out of attempts. The number was " << secret << ".\n";

        std::cout << "Play again? (y/n): ";
        if (!(std::cin >> again)) break;
    }
    return 0;
}
