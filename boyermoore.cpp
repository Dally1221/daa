#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAX_TEXT = 5000;
const int MAX_PATTERN = 500;

class StringMatcher {
private:
    char text[MAX_TEXT];
    char pattern[MAX_PATTERN];
    int last[256];
    int shift[MAX_PATTERN + 1];
    int border[MAX_PATTERN + 1];
    int textLength, patternLength;
    int comparisons;

    void buildBadCharacterTable() {
        for (int i = 0; i < 256; i++) last[i] = -1;
        for (int i = 0; i < patternLength; i++)
            last[(unsigned char)pattern[i]] = i;
    }

    void buildGoodSuffixTable() {
        for (int i = 0; i <= patternLength; i++) {
            shift[i] = 0;
            border[i] = 0;
        }

        int i = patternLength;
        int j = patternLength + 1;
        border[i] = j;

        while (i > 0) {
            while (j <= patternLength && pattern[i - 1] != pattern[j - 1]) {
                if (shift[j] == 0) shift[j] = j - i;
                j = border[j];
            }
            i--;
            j--;
            border[i] = j;
        }

        j = border[0];
        for (i = 0; i <= patternLength; i++) {
            if (shift[i] == 0) shift[i] = j;
            if (i == j) j = border[j];
        }
    }

public:
    StringMatcher(const char inputText[], const char inputPattern[]) {
        strncpy(text, inputText, MAX_TEXT - 1);
        text[MAX_TEXT - 1] = '\0';
        strncpy(pattern, inputPattern, MAX_PATTERN - 1);
        pattern[MAX_PATTERN - 1] = '\0';
        textLength = (int)strlen(text);
        patternLength = (int)strlen(pattern);
        comparisons = 0;
    }

    void search() {
        if (patternLength == 0 || patternLength > textLength) {
            cout << "Pattern not found.\n";
            return;
        }

        buildBadCharacterTable();
        buildGoodSuffixTable();

        int position = 0;
        int found = 0;
        comparisons = 0;

        cout << "Pattern found at index: ";
        while (position <= textLength - patternLength) {
            int j = patternLength - 1;
            while (j >= 0) {
                comparisons++;
                if (pattern[j] != text[position + j]) break;
                j--;
            }

            if (j < 0) {
                cout << position << " ";
                found++;
                position += shift[0];
            } else {
                int badCharacterShift =
                    j - last[(unsigned char)text[position + j]];
                position += max(shift[j + 1], badCharacterShift);
            }
        }

        if (found == 0) cout << "none";
        cout << '\n';
        cout << "Number of character comparisons = " << comparisons << '\n';
    }
};

int main() {
    char text[MAX_TEXT], pattern[MAX_PATTERN];

    cout << "Enter text (maximum " << MAX_TEXT - 1 << " characters): ";
    cin.getline(text, MAX_TEXT);
    cout << "Enter pattern (maximum " << MAX_PATTERN - 1 << " characters): ";
    cin.getline(pattern, MAX_PATTERN);

    StringMatcher matcher(text, pattern);
    matcher.search();
    return 0;
}
