#include <iostream>
using namespace std;

#define SIZE 6

class HashTable {
    int table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = -1;
    }

    int hash(int key) { return key % SIZE; }

    void insert(int key) {
        int index = hash(key);
        int start = index;

        while (table[index] != -1) {
            index = (index + 1) % SIZE;
            if (index == start) {
                cout << "Hash Table FULL!\n";
                return;
            }
        }
        table[index] = key;
        cout << "Inserted: " << key << " at index " << index << endl;
    }

    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < SIZE; i++)
            cout << i << " --> " << table[i] << endl;
    }
};

int main() {
    HashTable h;

    int n, key;
    cout << "How many values to insert (max 6): ";
    cin >> n;

    cout << "Enter " << n << " values:\n";
    for (int i = 0; i < n; i++) {
        cin >> key;
        h.insert(key);
    }

    h.display();
    return 0;
}

/*
=========== SAMPLE INPUT ===========
How many values to insert: 6
Enter values:
12 3 13 7 25 10

=========== SAMPLE OUTPUT ==========
Inserted 12 at index 0
Inserted 3 at index 3
Inserted 13 at index 1
Inserted 7 at index 1 -> collision -> index 2
Inserted 25 at index 1 -> collision -> 2 -> 4
Inserted 10 at index 4 -> collision -> 5

Hash Table:
0 --> 12
1 --> 13
2 --> 7
3 --> 3
4 --> 25
5 --> 10
*/
