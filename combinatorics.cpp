#include <iostream>
using namespace std;

const int MAX_N = 20;

class Combinatorics {
private:
    int n, r;
    int data[MAX_N];
    int chosen[MAX_N];
    long long count;

    void printChosen(int length) {
        cout << "{ ";
        for (int i = 0; i < length; i++) cout << chosen[i] << " ";
        cout << "} ";
        count++;
    }

    void printPermutation() {
        cout << "{ ";
        for (int i = 0; i < n; i++) cout << data[i] << " ";
        cout << "} ";
        count++;
    }

    void generatePermutations(int position) {
        if (position == n) {
            printPermutation();
            return;
        }
        for (int i = position; i < n; i++) {
            int temp = data[position];
            data[position] = data[i];
            data[i] = temp;

            generatePermutations(position + 1);

            temp = data[position];
            data[position] = data[i];
            data[i] = temp;
        }
    }

    void generateCombinations(int start, int depth) {
        if (depth == r) {
            printChosen(depth);
            return;
        }
        for (int value = start; value <= n - (r - depth) + 1; value++) {
            chosen[depth] = value;
            generateCombinations(value + 1, depth + 1);
        }
    }

    void generateSubsets(int position, int depth) {
        if (position == n) {
            printChosen(depth);
            return;
        }
        generateSubsets(position + 1, depth);
        chosen[depth] = data[position];
        generateSubsets(position + 1, depth + 1);
    }

public:
    Combinatorics(int total, int selection) {
        n = total;
        r = selection;
        count = 0;
        for (int i = 0; i < MAX_N; i++) {
            data[i] = i + 1;
            chosen[i] = 0;
        }
    }

    void showPermutations() {
        count = 0;
        cout << "\nPermutations:\n";
        generatePermutations(0);
        cout << "\nTotal permutations = " << count << "\n";
    }

    void showCombinations() {
        count = 0;
        cout << "\nCombinations:\n";
        generateCombinations(1, 0);
        cout << "\nTotal combinations = " << count << "\n";
    }

    void showSubsets() {
        count = 0;
        cout << "\nSubsets:\n";
        generateSubsets(0, 0);
        cout << "\nTotal subsets = " << count << "\n";
    }
};

int main() {
    int n, r;
    cout << "Enter n and r: ";
    cin >> n >> r;

    if (n < 0 || n > MAX_N || r < 0 || r > n) {
        cout << "Invalid input. Use 0 <= r <= n and n <= " << MAX_N << ".\n";
        return 0;
    }

    Combinatorics object(n, r);
    object.showPermutations();
    object.showCombinations();
    object.showSubsets();
    return 0;
}
