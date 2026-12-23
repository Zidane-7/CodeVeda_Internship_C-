#include <bits/stdc++.h>
using namespace std;

int main() {
    int secretNumber, guess;
    int attempts = 0;
    srand(static_cast<unsigned int>(time(0)));

    secretNumber = rand() % 100 + 1;

    cout << "NUMBER GUESSING GAME" << endl;
    
    cout << "Try to guess the number between 1 to 100!" << endl;

    do {
        cout << "\nEnter your guess: ";
        cin >> guess;

        attempts++;

        if (guess < 1 || guess > 100) {
            cout << "Please enter a number between 1 and 100." << endl;
        }
        else if (guess < secretNumber) {
            cout << "Too low! Try a higher number." << endl;
        }
        else if (guess > secretNumber) {
            cout << "Too high! Try a lower number." << endl;
        }
        else {
            cout << "\nCongratulations! You guessed correctly."
                 << endl;
            cout << "The secret number was: "
                 << secretNumber << endl;
            cout << "Total attempts: " << attempts << endl;
        }

    } while (guess != secretNumber);

    return 0;
}
