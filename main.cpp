#include <iostream>
#include <string>
#include <random>
#include <ctime>
#include <cctype>
#include <algorithm>
using namespace std;

// Animated typing effect
void typeText(string text) {
    for (int i = 0; i < text.length(); i++) {
        cout << text[i];
    }

}

// Draw hangman stages
void drawHangman(int attempts) {
    cout << endl;

    if (attempts == 6)
        cout << "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n";
    else if (attempts == 5)
        cout << "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n";
    else if (attempts == 4)
        cout << "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n";
    else if (attempts == 3)
        cout << "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n";
    else if (attempts == 2)
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n";
    else if (attempts == 1)
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n";
    else
        cout << "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n";
}

// Display current word progress
void displayWord(const char guessed[], int size) {
    for (int i = 0; i < size; i++) {
        cout << guessed[i] << " ";
    }
    cout << endl;
}

// Check if letter already used
bool alreadyUsed(char guess, const char used[], int count) {
    for (int i = 0; i < count; i++) {
        if (used[i] == guess)
            return true;
    }
    return false;
}

// Update word if guess is correct
bool updateWord(char guess, const string& word, char guessed[]) {
    bool found = false;

    for (int i = 0; i < (int)word.length(); i++) {

    if (word[i] == guess) {
        guessed[i] = guess;
        found = true;
    }
}

    return found;
}

// Check if player completed word
bool isComplete(const char guessed[], int size) {
    for (int i = 0; i < size; i++) {
        if (guessed[i] == '_')
            return false;
    }

    return true;
}

// Reveal one hidden letter
void giveHint(const string& word, char guessed[], int size) {
    for (int i = 0; i < size; i++) {
        if (guessed[i] == '_') {
            guessed[i] = word[i];
            typeText("\nHint used! A letter was revealed.\n");
            return;
        }
    }
}

// Show remaining alphabet letters
void showRemainingLetters(const char used[], int usedCount) {
    cout << "Remaining Letters: ";

    for (char c = 'a'; c <= 'z'; c++) {
        bool usedLetter = false;

        for (int i = 0; i < usedCount; i++) {
            if (used[i] == c) {
                usedLetter = true;
                break;
            }
        }

        if (!usedLetter)
            cout << c << " ";
    }

    cout << endl;
}

int main() {

    mt19937 rng(time(0));

    // Categories
    string programming[] = {
        "function", "array", "pointer", "loop"
    };

    string datatypes[] = {
        "integer", "string", "float", "double"
    };

    string keywords[] = {
        "break", "continue", "namespace", "return"
    };

    // Word definitions
    string definitions[] = {
        "Function: reusable block of code.",
        "Array: stores multiple values.",
        "Pointer: stores memory address.",
        "Loop: repeats instructions.",
        "Integer: whole number data type.",
        "String: stores text.",
        "Float: decimal number type.",
        "Double: high precision decimal type.",
        "Break: exits a loop.",
        "Continue: skips current loop iteration.",
        "Namespace: organizes code.",
        "Return: sends value back from function."
    };

    int score = 0;
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {

        typeText("\n==========================\n");
        typeText("        HANGMAN\n");
        typeText("==========================\n");
        typeText("1. Single Player\n");
        typeText("2. Multiplayer\n");
        typeText("3. Add Custom Word\n");
        typeText("4. Exit\n");
        typeText("Choose Option: ");

        int menu;
        cin >> menu;

        if (menu == 4) {
            typeText("\nThanks for playing!\n");
            break;
        }

        string word;
        string definition;
        string categoryHint;

        // Add custom word
        if (menu == 3) {
            typeText("\nEnter custom word: ");
            cin >> word;

            typeText("Enter custom hint: ");
            cin.ignore();
            getline(cin, categoryHint);

            definition = "Custom word added by player.";
        }

        // Multiplayer mode
        else if (menu == 2) {
            typeText("\nPlayer 1, enter word: ");
            cin >> word;

            typeText("Enter category hint: ");
            cin.ignore();
            getline(cin, categoryHint);

            definition = "Multiplayer custom word.";

            // Clear screen effect
            for (int i = 0; i < 50; i++)
                cout << endl;

            typeText("Player 2's turn!\n");
        }

        // Single player mode
        else {

            typeText("\nChoose Category:\n");
            typeText("1. Programming\n");
            typeText("2. Data Types\n");
            typeText("3. Keywords\n");
            typeText("Choice: ");

            int choice;
            cin >> choice;

            string* words;
            int wordCount;
            int definitionStart = 0;

            if (choice == 1) {
                words = programming;
                wordCount = 4;
                categoryHint = "Programming Concepts";
                definitionStart = 0;
            }
            else if (choice == 2) {
                words = datatypes;
                wordCount = 4;
                categoryHint = "Data Types";
                definitionStart = 4;
            }
            else {
                words = keywords;
                wordCount = 4;
                categoryHint = "C++ Keywords";
                definitionStart = 8;
            }

            shuffle(words, words + wordCount, rng);

            word = words[0];

            // Match word with definition
            for (int i = 0; i < wordCount; i++) {
                if (words[i] == word) {
                    definition = definitions[definitionStart + i];
                }
            }
        }

        int size = word.length();

        char guessed[50];
        char used[26];

        int usedCount = 0;
        int attempts = 6;
        int hintTokens = 2;

        // Fill guessed array with underscores
        for (int i = 0; i < size; i++) {
            guessed[i] = '_';
        }

        // Main game loop
        while (attempts > 0) {

            drawHangman(attempts);

            cout << "\nWord: ";
            displayWord(guessed, size);

            cout << "Attempts Left: " << attempts << endl;
            cout << "Score: " << score << endl;
            cout << "Hints Remaining: " << hintTokens << endl;

            cout << "Category Hint: " << categoryHint << endl;

            // Show used letters
            cout << "Used Letters: ";
            for (int i = 0; i < usedCount; i++) {
                cout << used[i] << " ";
            }
            cout << endl;

            // Show remaining alphabet
            showRemainingLetters(used, usedCount);

            typeText("Enter letter (! for hint): ");

            char input;
            cin >> input;

            input = tolower(input);

            // Hint system
            if (input == '!') {

                if (hintTokens > 0) {
                    giveHint(word, guessed, size);
                    hintTokens--;
                    attempts--;
                }
                else {
                    typeText("No hints remaining!\n");
                }

                continue;
            }

            // Validate input
            if (!isalpha(input)) {
                typeText("Invalid input.\n");
                continue;
            }

            // Prevent repeated guesses
            if (alreadyUsed(input, used, usedCount)) {
                typeText("Letter already used.\n");
                continue;
            }

            // Store used letter
            used[usedCount++] = input;

            // Check guess
            if (updateWord(input, word, guessed)) {
                typeText("Correct!\n");
                score += 10;
            }
            else {
                typeText("Wrong!\n");
                attempts--;
                score -= 2;
            }

            // Win condition
            if (isComplete(guessed, size)) {
                typeText("\nYou Win!\n");
                typeText("Word: " + word + "\n");
                score += 20;
                break;
            }
        }

        // Lose condition
        if (attempts == 0) {
            drawHangman(attempts);
            typeText("\nGame Over!\n");
            typeText("The word was: " + word + "\n");
        }

        // Display definition after game
        typeText("\nWord Definition:\n");
        typeText(definition + "\n");

        typeText("\nPlay Again? (y/n): ");
        cin >> playAgain;
    }

    cout << "\nThanks for playing!" << endl;
    return 0;
}