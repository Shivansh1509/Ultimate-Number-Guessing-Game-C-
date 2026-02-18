#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>
#include <cmath>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void beep(int freq = 1000, int duration = 200) {
#ifdef _WIN32
    Beep(freq, duration);
#else
    cout << "\a";
#endif
}

void color(const string& text, const string& code) {
    cout << "\033[" << code << "m" << text << "\033[0m";
}

struct Score {
    string difficulty;
    int bestAttempts;
    int range;
    int maxAttempts;
};

void saveHighScore(const Score& s) {
    ofstream file("highscores.txt", ios::app);
    if (file.is_open()) {
        file << s.difficulty << " "
             << s.bestAttempts << " "
             << s.range << " "
             << s.maxAttempts << "\n";
        file.close();
    }
}

int loadBestScore(const string& diff, int range, int maxAtt) {
    ifstream file("highscores.txt");
    string d;
    int attempts, r, m;
    int best = 9999;

    if (file.is_open()) {
        while (file >> d >> attempts >> r >> m) {
            if (d == diff && r == range && m == maxAtt) {
                if (attempts < best)
                    best = attempts;
            }
        }
        file.close();
    }

    return (best == 9999) ? 0 : best;
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

bool getValidNumber(int& num) {
    cin >> num;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}

int main() {
    srand(time(0));
    clearScreen();

    color("========================================\n", "1;36");
    color("   ULTIMATE NUMBER GUESSING GAME\n", "1;35");
    color("========================================\n\n", "1;36");

    char playAgain;

    do {
        int range = 100, maxAttempts = 7;
        string difficultyName;

        cout << "Choose your challenge:\n\n";
        color("1. Easy     (1 - 50,  10 attempts)\n", "1;32");
        color("2. Medium   (1 - 100,  7 attempts)\n", "1;33");
        color("3. Hard     (1 - 500,  5 attempts)\n", "1;31");
        color("4. Custom\n\n", "1;35");

        int choice;
        cout << "Enter choice (1-4): ";

        if (!getValidNumber(choice)) {
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {
        case 1:
            range = 50;
            maxAttempts = 10;
            difficultyName = "Easy";
            break;
        case 2:
            range = 100;
            maxAttempts = 7;
            difficultyName = "Medium";
            break;
        case 3:
            range = 500;
            maxAttempts = 5;
            difficultyName = "Hard";
            break;
        case 4:
            cout << "Enter max number: ";
            if (!getValidNumber(range) || range <= 0) {
                cout << "Invalid range!\n";
                continue;
            }

            cout << "Enter max attempts: ";
            if (!getValidNumber(maxAttempts) || maxAttempts <= 0) {
                cout << "Invalid attempts!\n";
                continue;
            }

            difficultyName = "Custom";
            break;
        default:
            cout << "Invalid choice!\n";
            continue;
        }

        int number = rand() % range + 1;
        int attempts = 0;
        bool won = false;

        int bestScore = loadBestScore(difficultyName, range, maxAttempts);

        if (bestScore > 0) {
            cout << "\nCurrent Best: " << bestScore << " attempts\n";
        } else {
            cout << "\nNo record yet!\n";
        }

        color("\nGame Starting...\n\n", "1;34");

        while (attempts < maxAttempts) {
            int guess;
            cout << "Guess (" << attempts + 1 << "/" << maxAttempts << "): ";

            if (!getValidNumber(guess)) {
                cout << "Invalid input! Try again.\n";
                continue;
            }

            if (guess < 1 || guess > range) {
                cout << "Enter number between 1 and " << range << "\n";
                continue;
            }

            attempts++;

            if (guess == number) {
                won = true;
                color("\nCORRECT!\n", "1;42");
                cout << "You guessed it in " << attempts << " attempts!\n";

                if (bestScore == 0 || attempts < bestScore) {
                    color("NEW HIGH SCORE!\n", "1;33");
                    Score newRecord = {difficultyName, attempts, range, maxAttempts};
                    saveHighScore(newRecord);
                }
                break;
            }

            int diff = abs(guess - number);

            if (guess > number)
                cout << "Too HIGH! ";
            else
                cout << "Too LOW! ";

            if (diff <= 5) cout << "Very Hot!\n";
            else if (diff <= 15) cout << "Warm\n";
            else cout << "Cold\n";

            cout << "Remaining attempts: "
                 << maxAttempts - attempts << "\n\n";
        }

        if (!won) {
            color("\nGAME OVER!\n", "1;41");
            cout << "The number was: " << number << "\n";
        }

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;
        cout << "\n";

    } while (playAgain == 'y' || playAgain == 'Y');

    color("Thanks for playing!\n", "1;35");
    return 0;
}
