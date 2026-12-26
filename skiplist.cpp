#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
using namespace std;

const int MAX_LEVEL = 8;

class SkipList {
private:
    struct Node {
        int key;
        Node *forward[MAX_LEVEL + 1];
        Node(int value) {
            key = value;
            for (int i = 0; i <= MAX_LEVEL; i++) forward[i] = NULL;
        }
    };

    Node *head;
    int currentLevel;

    int randomLevel() {
        int level = 0;
        while (rand() % 2 == 0 && level < MAX_LEVEL) level++;
        return level;
    }

public:
    SkipList() {
        head = new Node(INT_MIN);
        currentLevel = 0;
        srand((unsigned int)time(NULL));
    }

    ~SkipList() {
        Node *current = head->forward[0];
        while (current != NULL) {
            Node *next = current->forward[0];
            delete current;
            current = next;
        }
        delete head;
    }

    bool search(int key) const {
        Node *current = head;
        for (int level = currentLevel; level >= 0; level--) {
            while (current->forward[level] != NULL &&
                   current->forward[level]->key < key)
                current = current->forward[level];
        }
        current = current->forward[0];
        return current != NULL && current->key == key;
    }

    bool insert(int key) {
        Node *update[MAX_LEVEL + 1];
        Node *current = head;

        for (int level = currentLevel; level >= 0; level--) {
            while (current->forward[level] != NULL &&
                   current->forward[level]->key < key)
                current = current->forward[level];
            update[level] = current;
        }

        current = current->forward[0];
        if (current != NULL && current->key == key) return false;

        int newLevel = randomLevel();
        if (newLevel > currentLevel) {
            for (int i = currentLevel + 1; i <= newLevel; i++)
                update[i] = head;
            currentLevel = newLevel;
        }

        Node *newNode = new Node(key);
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
        return true;
    }

    bool remove(int key) {
        Node *update[MAX_LEVEL + 1];
        Node *current = head;

        for (int level = currentLevel; level >= 0; level--) {
            while (current->forward[level] != NULL &&
                   current->forward[level]->key < key)
                current = current->forward[level];
            update[level] = current;
        }

        current = current->forward[0];
        if (current == NULL || current->key != key) return false;

        for (int i = 0; i <= currentLevel; i++) {
            if (update[i]->forward[i] != current) break;
            update[i]->forward[i] = current->forward[i];
        }
        delete current;

        while (currentLevel > 0 && head->forward[currentLevel] == NULL)
            currentLevel--;
        return true;
    }

    void display() const {
        for (int level = currentLevel; level >= 0; level--) {
            cout << "Level " << level << ": ";
            Node *current = head->forward[level];
            while (current != NULL) {
                cout << current->key << " ";
                current = current->forward[level];
            }
            cout << '\n';
        }
        if (head->forward[0] == NULL) cout << "Skip list is empty.\n";
    }
};

int main() {
    SkipList list;
    int n, value;

    cout << "How many keys do you want to insert? ";
    cin >> n;
    if (n < 0) {
        cout << "Invalid number of keys.\n";
        return 0;
    }

    cout << "Enter keys:\n";
    for (int i = 0; i < n; i++) {
        cin >> value;
        if (!list.insert(value)) cout << value << " already exists; duplicate ignored.\n";
    }

    cout << "\nSkip List:\n";
    list.display();

    cout << "\nEnter key to search: ";
    cin >> value;
    cout << (list.search(value) ? "Key found.\n" : "Key not found.\n");

    cout << "Enter key to delete: ";
    cin >> value;
    cout << (list.remove(value) ? "Key deleted.\n" : "Key not present.\n");

    cout << "\nSkip List after deletion:\n";
    list.display();
    return 0;
}
