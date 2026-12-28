#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <random>
#include <algorithm>

#define RO_WORDS_PATH "assets/ro_words.txt"
#define ENG_WORDS_PATH "assets/eng_words.txt"

using namespace std;

// Project: Console Wordle
// Author: Sewmo
// Started: 8/18/2025
// Finalized: 8/19/2025


// toUpper: Converts given word to lower case letters;
void toUpper(string& word) {
    for (size_t i = 0; i < word.size(); i++) {
        word[i] = toupper((unsigned char)word[i]);
    }
}

// printWordle: Print the wordle title screen;
void printWordle() {
    cout << R"( 
    =========================================================
    $$\      $$\                           $$\ $$\              
    $$ | $\  $$ |                          $$ |$$ |             
    $$ |$$$\ $$ | $$$$$$\   $$$$$$\   $$$$$$$ |$$ | $$$$$$\    
    $$ $$ $$\$$ |$$  __$$\ $$  __$$\ $$  __$$ |$$ |$$  __$$\   
    $$$$  _$$$$ |$$ /  $$ |$$ |  \__|$$ /  $$ |$$ |$$$$$$$$ |  
    $$$  / \$$$ |$$ |  $$ |$$ |      $$ |  $$ |$$ |$$   ____| 
    $$  /   \$$ |\$$$$$$  |$$ |      \$$$$$$$ |$$ |\$$$$$$$\  
    \__/     \__| \______/ \__|       \_______|\__| \_______| 
    =========================================================
    )" << endl;
}

// printFeedback: Prints the feedback for the guessed word;
void printFeedback(const string& targetWord, const string& guessWord, size_t targetSize) {

    vector<char> result(targetSize);                // Stores G, Y, B for each letter.
    vector<bool> targetMatched(targetSize, false);  // Marks which letters in targetWord have been matched
    vector<bool> guessMatched(targetSize, false);   // Marks which letters in guessWord have been processed

    // First Pass: Green
    for (size_t i = 0; i < guessWord.size(); i++) {
        if (guessWord[i] == targetWord[i]) {
            result[i] = 'G';
            targetMatched[i] = true;
            guessMatched[i] = true;
        } 
    }

    // Second Pass: Yellow
    for (size_t i = 0; i < guessWord.size(); i++) {
        if (guessMatched[i]) continue;
        for (size_t j = 0; j < guessWord.size(); j++) {
            if (!targetMatched[j] && guessWord[i] == targetWord[j]) {
                result[i] = 'Y';
                targetMatched[j] = true;
                guessMatched[i] = false;
                break;
            }
        }
    }

    // Third Pass: Black
    for (size_t i = 0; i < guessWord.size(); i++) {
        if (!guessMatched[i]) {
            result[i] = 'B';
        }
    }

    // Output the feedback
    for (size_t i = 0; i < guessWord.size(); i++) {
        if (result[i] == 'G') cout << "\033[42m" << guessWord[i] << "\033[0m "; // green background
        else if (result[i] == 'Y') cout << "\033[43m" << guessWord[i] << "\033[0m "; // yellow
        else cout << "\033[47m" << guessWord[i] << "\033[0m "; // white/gray
    }

}

// loadWords: Fetches the words from file and returns a words vector;
vector<string> loadWords(const string& filePath, size_t targetSize) {
    vector<string> wordsList;
    string word;

    ifstream file(filePath);
    while(file && getline(file, word)) {
        word.erase(remove_if(word.begin(), word.end(), ::isspace), word.end());
        if (word.size() == targetSize) {
            toUpper(word);
            wordsList.push_back(word);
        }
    }

    file.close();

    return wordsList;

}

// validWord: Check if the guessed word is valid;
bool validWord(vector<string> wordsList, size_t targetSize, const string& guessWord) {

    bool validLength = false;
    bool validFind = false;

    // Check if the word's size is valid
    if (guessWord.size() == targetSize) {
        validLength = true;
    }

    // Check if the word is in the dictionary
    for (size_t i = 0; i < wordsList.size(); i++) {
        if (wordsList[i] == guessWord) {
            validFind = true;
            break;
        }
    }

    // Return the result
    if (validLength && validFind) {
        return true;
    } else {
        return false;
    }

}

// getRandomWord: Fetches a random word from the file;
string getRandomWord(vector<string> wordsList, mt19937& gen) {
    uniform_int_distribution<> distrib(0, wordsList.size() - 1);
    string chosen = wordsList[distrib(gen)];
    toUpper(chosen);
    return chosen;
}

// main: Main execution function;
int main() {

    const int GUESS_WORD_SIZE = 5;
    const int GUESS_AMOUNT = 6;

    const bool USING_ENGLISH = true;

    vector<string> wordsList;

    if (USING_ENGLISH == true) {
        wordsList = loadWords(ENG_WORDS_PATH, GUESS_WORD_SIZE);
    } else {
        wordsList = loadWords(RO_WORDS_PATH, GUESS_WORD_SIZE);
    }

    random_device rd;
    mt19937 gen(rd());

    string guessWord;
    string targetWord = getRandomWord(wordsList, gen);
    toUpper(targetWord);

    int guesses = GUESS_AMOUNT;

    system("cls");
    printWordle();
    cout << "Press enter to continue..." << endl;
    cin.get();

    while (guesses > 0 && guessWord != targetWord) {
        cout << "Guesses: " << guesses << endl;
        cout << "Your guess: ";
        cin >> guessWord;
        toUpper(guessWord);
        cout << endl;
        if (validWord(wordsList, GUESS_WORD_SIZE, guessWord) == true) {
            printFeedback(targetWord, guessWord, GUESS_WORD_SIZE);
            guesses--;
        } else {
            cout << "Invalid guess! Enter a valid word that is 5 characters." << endl;
        }
    }

    cout << "Press enter to continue..." << endl;
    cin.get();

    if (guesses > 0) {
        system("cls");
        cout << "You won the game! The word was: " << targetWord << endl;
    } else if (guessWord != targetWord) {
        system("cls");
        cout << "You ran out of guesses! The word was: " << targetWord << endl;
    }

    return 0;
}