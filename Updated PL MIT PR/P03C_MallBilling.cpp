#include <iostream>
using namespace std;

struct Node {
    int id;
    string name;
    int qty;
    float price;
    Node* next;
};

Node* head = NULL;

Node* createNode(int id, string name, int qty, float price) {
    Node* n = new Node;
    n->id = id;
    n->name = name;
    n->qty = qty;
    n->price = price;
    n->next = NULL;
    return n;
}

void insertRecord() {
    int id, qty; float price; string name;
    cout << "Enter ID Name Qty Price: ";
    cin >> id >> name >> qty >> price;

    Node* n = createNode(id, name, qty, price);

    if (!head) { head = n; return; }

    Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
}

void display() {
    if (!head) { cout << "Empty.\n"; return; }

    cout << "\nID  Name  Qty  Price\n";
    Node* t = head;
    while (t) {
        cout << t->id << "  " << t->name << "  "
             << t->qty << "  " << t->price << endl;
        t = t->next;
    }
}

void searchRecord() {
    int id;
    cout << "Enter Item ID: ";
    cin >> id;

    Node* t = head;
    while (t) {
        if (t->id == id) {
            cout << "FOUND → " << t->name << ", Qty=" << t->qty
                 << ", Price=" << t->price << endl;
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void updateRecord() {
    int id;
    cout << "Enter Item ID: ";
    cin >> id;

    Node* t = head;
    while (t) {
        if (t->id == id) {
            cout << "Enter new Name Qty Price: ";
            cin >> t->name >> t->qty >> t->price;
            cout << "Updated.\n";
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void deleteRecord() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    if (head && head->id == id) {
        Node* d = head;
        head = head->next;
        delete d;
        cout << "Deleted.\n";
        return;
    }

    Node* t = head;
    while (t->next && t->next->id != id)
        t = t->next;

    if (t->next) {
        Node* d = t->next;
        t->next = d->next;
        delete d;
        cout << "Deleted.\n";
    } else cout << "Not Found.\n";
}

void sortRecords() {
    for (Node* i = head; i; i = i->next)
        for (Node* j = i->next; j; j = j->next)
            if (i->id > j->id)
                swap(i->id, j->id), swap(i->name, j->name),
                swap(i->qty, j->qty), swap(i->price, j->price);
}

int main() {
    int ch;
    do {
        cout << "\n--- Mall Billing System ---\n";
        cout << "1.Insert\n2.Update\n3.Search\n4.Sort\n5.List\n6.Delete\n7.Exit\n";
        cin >> ch;

        if (ch==1) insertRecord();
        else if (ch==2) updateRecord();
        else if (ch==3) searchRecord();
        else if (ch==4) sortRecords();
        else if (ch==5) display();
        else if (ch==6) deleteRecord();

    } while (ch != 7);
}

/*
-------------- SAMPLE INPUT ----------------
1
101 Soap 3 40
1
56 Chips 2 20
5

-------------- SAMPLE OUTPUT ---------------
ID  Name  Qty  Price
101 Soap 3 40
56 Chips 2 20
*/
