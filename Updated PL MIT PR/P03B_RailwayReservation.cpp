#include <iostream>
using namespace std;

struct Node {
    int tno;
    string name;
    string src, dest;
    float fare;
    Node* next;
};

Node* head = NULL;

Node* createNode(int tno, string name, string src, string dest, float fare) {
    Node* n = new Node;
    n->tno = tno;
    n->name = name;
    n->src = src;
    n->dest = dest;
    n->fare = fare;
    n->next = NULL;
    return n;
}

void insertRecord() {
    int tno; string name, src, dest; float fare;
    cout << "Enter TicketNo Name Source Destination Fare: ";
    cin >> tno >> name >> src >> dest >> fare;

    Node* n = createNode(tno, name, src, dest, fare);

    if (!head) { head = n; return; }

    Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
}

void display() {
    if (!head) { cout << "No Records.\n"; return; }
    cout << "\nTNo  Name  From  To  Fare\n";
    Node* t = head;
    while (t) {
        cout << t->tno << "  " << t->name << "  "
             << t->src << "  " << t->dest << "  " << t->fare << endl;
        t = t->next;
    }
}

void searchRecord() {
    int tno;
    cout << "Enter Ticket No: ";
    cin >> tno;

    Node* t = head;
    while (t) {
        if (t->tno == tno) {
            cout << "FOUND → " << t->name << " " << t->src << "→" << t->dest << endl;
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void updateRecord() {
    int tno;
    cout << "Enter Ticket No: ";
    cin >> tno;

    Node* t = head;
    while (t) {
        if (t->tno == tno) {
            cout << "Enter New Name Source Destination Fare: ";
            cin >> t->name >> t->src >> t->dest >> t->fare;
            cout << "Updated.\n";
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void deleteRecord() {
    if (!head) return;

    int tno;
    cout << "Enter Ticket No: ";
    cin >> tno;

    if (head->tno == tno) {
        Node* d = head;
        head = head->next;
        delete d;
        cout << "Deleted.\n";
        return;
    }

    Node* t = head;
    while (t->next && t->next->tno != tno)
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
            if (i->tno > j->tno)
                swap(i->tno, j->tno), swap(i->name, j->name),
                swap(i->src, j->src), swap(i->dest, j->dest),
                swap(i->fare, j->fare);
    cout << "Sorted.\n";
}

int main() {
    int ch;
    do {
        cout << "\n--- Railway Reservation System ---\n";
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
-------------- SAMPLE INPUT --------------
1
1201 Ajay Pune Mumbai 450
1
1210 Riya Delhi Jaipur 600
5

-------------- SAMPLE OUTPUT -------------
TNo  Name  From  To  Fare
1201 Ajay Pune Mumbai 450
1210 Riya Delhi Jaipur 600
*/
