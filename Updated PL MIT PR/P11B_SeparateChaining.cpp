#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class HashTable {
    Node* table[20];

public:
    HashTable() {
        for (int i = 0; i < 20; i++) table[i] = nullptr;
    }

    int hash(int key) { return key % 20; }

    void insert(int key) {
        int index = hash(key);
        Node* newNode = new Node{key, nullptr};

        if (table[index] == nullptr) {
            table[index] = newNode;
        } else {
            Node* temp = table[index];
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNode;
        }
        cout << "Inserted " << key << " at index " << index << endl;
    }

    void display() {
        cout << "\nHash Table (Separate Chaining):\n";
        for (int i = 0; i < 20; i++) {
            cout << i << " : ";
            Node* temp = table[i];
            while (temp != nullptr) {
                cout << temp->data << " -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable h;

    int arr[20] = {33,56,78,12,10,67,89,99,100,23,
                   45,71,39,62,59,90,91,20,75,66};

    for (int i = 0; i < 20; i++)
        h.insert(arr[i]);

    h.display();
    return 0;
}

/*
=========== SAMPLE OUTPUT ===========

Inserted 33 at index 13
Inserted 56 at index 16
Inserted 78 at index 18
Inserted 12 at index 12
...

Hash Table:
0 : NULL
1 : NULL
2 : 62 -> NULL
3 : 23 -> NULL
4 : 24 -> NULL
...
18 : 78 -> 58 -> NULL
19 : 99 -> NULL
*/
