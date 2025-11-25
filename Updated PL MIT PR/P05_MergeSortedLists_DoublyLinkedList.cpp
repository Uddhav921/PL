#include <iostream>
using namespace std;

struct Node {
    int marks;
    Node* prev;
    Node* next;
};

class DoublyList {
public:
    Node* head;

    DoublyList() {
        head = NULL;
    }

    // Insert at end
    void insertEnd(int x) {
        Node* n = new Node;
        n->marks = x;
        n->next = NULL;
        n->prev = NULL;

        if (head == NULL) {
            head = n;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = n;
        n->prev = temp;
    }

    // Display list
    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->marks << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Sort using simple bubble sort
    void sortList() {
        if (head == NULL) return;

        for (Node* i = head; i->next != NULL; i = i->next) {
            for (Node* j = i->next; j != NULL; j = j->next) {
                if (i->marks > j->marks) {
                    int t = i->marks;
                    i->marks = j->marks;
                    j->marks = t;
                }
            }
        }
    }
};

// Merge two sorted doubly linked lists
Node* mergeLists(Node* h1, Node* h2) {
    if (h1 == NULL) return h2;
    if (h2 == NULL) return h1;

    Node* result = NULL;

    if (h1->marks < h2->marks) {
        result = h1;
        result->next = mergeLists(h1->next, h2);
        if (result->next) result->next->prev = result;
    }
    else {
        result = h2;
        result->next = mergeLists(h1, h2->next);
        if (result->next) result->next->prev = result;
    }
    return result;
}

int main() {
    DoublyList L1, L2;
    int n1, n2, x;

    cout << "Enter number of students in List 1: ";
    cin >> n1;

    cout << "Enter marks:\n";
    for (int i = 0; i < n1; i++) {
        cin >> x;
        L1.insertEnd(x);
    }

    cout << "Enter number of students in List 2: ";
    cin >> n2;

    cout << "Enter marks:\n";
    for (int i = 0; i < n2; i++) {
        cin >> x;
        L2.insertEnd(x);
    }

    cout << "\nSorting List 1...\n";
    L1.sortList();
    L1.display();

    cout << "Sorting List 2...\n";
    L2.sortList();
    L2.display();

    cout << "\nMerging the two sorted lists...\n";
    Node* mergedHead = mergeLists(L1.head, L2.head);

    cout << "Final Merged Sorted List: ";
    Node* temp = mergedHead;
    while (temp != NULL) {
        cout << temp->marks << " ";
        temp = temp->next;
    }
    cout << endl;

    return 0;
}

/*
---------------- SAMPLE INPUT / OUTPUT ----------------

Enter number of students in List 1: 4
Enter marks:
50 90 40 70

Enter number of students in List 2: 3
Enter marks:
85 55 30

Sorting List 1...
40 50 70 90

Sorting List 2...
30 55 85

Merging the two sorted lists...
Final Merged Sorted List: 30 40 50 55 70 85 90

---------------------------------------------------------
*/
