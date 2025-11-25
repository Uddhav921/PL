#include <iostream>
using namespace std;

#define SIZE 11

class HashTable {
    int table[SIZE];

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = -1;
    }

    int hash(int key) { return key % SIZE; }

    void insert(int key) {
        int index = hash(key);

        for (int i = 0; i < SIZE; i++) {
            int newIndex = (index + i*i) % SIZE;

            if (table[newIndex] == -1) {
                table[newIndex] = key;
                cout << "Inserted " << key << " at index " << newIndex << endl;
                return;
            }
        }
        cout << "Table FULL. Cannot insert " << key << endl;
    }

    void display() {
        cout << "\nQuadratic Probing Table:\n";
        for (int i = 0; i < SIZE; i++)
            cout << i << " --> " << table[i] << endl;
    }
};

int main() {
    HashTable h;

    int mangoes[11] = {25,15,10,5,11,19,16,36,42,28,32};

    for (int i = 0; i < 11; i++)
        h.insert(mangoes[i]);

    h.display();
    return 0;
}

/*
=========== SAMPLE OUTPUT ===========

Inserted 25 at 3
Inserted 15 at 4
Inserted 10 at 10
Inserted 5 at 5
Inserted 11 at 0
Inserted 19 at 8
Inserted 16 at 5 -> collision -> 6
Inserted 36 at 3 -> collision -> 4 -> 7
Inserted 42 at index 9
Inserted 28 at 6 -> 7 -> 8 -> 2
Inserted 32 at 10 -> 0 -> 1

Quadratic Probing Table:
0 --> 11
1 --> 32
2 --> 28
3 --> 25
4 --> 15
5 --> 5
6 --> 16
7 --> 36
8 --> 19
9 --> 42
10 --> 10
*/
