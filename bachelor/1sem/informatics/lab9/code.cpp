#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
using namespace std;

// Check whether a character is a consonant
bool isConsonant(char c) {
    c = tolower(c);

    return c >= 'a' && c <= 'z' &&
           c != 'a' && c != 'e' && c != 'i' &&
           c != 'o' && c != 'u' && c != 'y';
}

// Create the first file
void createFile() {
    ofstream file("F1.txt");

    if (!file) {
        cout << "Error opening F1.txt!" << endl;
        return;
    }

    file << "apple is a tasty fruit" << endl;
    file << "banana is yellow" << endl;
    file << "apple pie is delicious" << endl;
    file << "orange is rich in vitamins" << endl;
    file << "I like apple juice" << endl;
    file << "grapes are sweet" << endl;
    file << "an apple a day" << endl;
    file << "water is important" << endl;
    file << "apple trees grow in gardens" << endl;
    file << "strawberries are red" << endl;
    file << "this apple is green" << endl;

    file.close();
}

// Print file contents
void printFile(const char* filename) {
    ifstream file(filename);

    if (!file) {
        cout << "Error opening " << filename << "!" << endl;
        return;
    }

    char line[256];

    while (file.getline(line, 256)) {
        cout << line << endl;
    }

    file.close();
}

// Copy lines containing the first word
void copyLines() {
    ifstream input("F1.txt");
    ofstream output("F2.txt");

    if (!input || !output) {
        cout << "Error opening files!" << endl;
        return;
    }

    char line[256];
    char firstWord[50] = "";

    // Read the first word of the first line
    if (input >> firstWord) {
        input.ignore(1000, '\n');

        // Return to the beginning of the file
        input.clear();
        input.seekg(0);

        while (input.getline(line, 256)) {
            char copy[256];
            strcpy(copy, line);

            char* word = strtok(copy, " ,.!?;:\t");

            while (word != NULL) {
                if (strcmp(word, firstWord) == 0) {
                    output << line << endl;
                    break;
                }

                word = strtok(NULL, " ,.!?;:\t");
            }
        }
    }

    input.close();
    output.close();
}

// Count consonants in the last line
void countConsonants() {
    ifstream file("F2.txt");

    if (!file) {
        cout << "Error opening F2.txt!" << endl;
        return;
    }

    char line[256];
    char lastLine[256] = "";

    while (file.getline(line, 256)) {
        strcpy(lastLine, line);
    }

    file.close();

    int count = 0;

    for (int i = 0; lastLine[i] != '\0'; i++) {
        if (isConsonant(lastLine[i])) {
            count++;
        }
    }

    cout << "\nLast line of F2: " << lastLine << endl;
    cout << "Number of consonants: " << count << endl;
}

int main() {
    createFile();

    cout << "Contents of F1:" << endl;
    printFile("F1.txt");

    copyLines();

    cout << "\nContents of F2:" << endl;
    printFile("F2.txt");

    countConsonants();

    return 0;
}