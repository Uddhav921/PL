#include <iostream>
using namespace std;

struct Node {
    int prn;
    string name;
    float cgpa;
    string company;
    Node* next;
};

Node* head = NULL;

Node* createNode(int prn, string name, float cgpa, string company) {
    Node* t = new Node;
    t->prn = prn;
    t->name = name;
    t->cgpa = cgpa;
    t->company = company;
    t->next = NULL;
    return t;
}

void insertRecord() {
    int prn; float cgpa; string name, company;
    cout << "Enter PRN Name CGPA Company: ";
    cin >> prn >> name >> cgpa >> company;

    Node* n = createNode(prn, name, cgpa, company);

    if (!head) { head = n; return; }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
}

void display() {
    if (!head) { cout << "No Records.\n"; return; }
    cout << "\nPRN  Name  CGPA  Company\n";
    Node* t = head;
    while (t) {
        cout << t->prn << "  " << t->name << "  "
             << t->cgpa << "  " << t->company << endl;
        t = t->next;
    }
}

void searchRecord() {
    int prn;
    cout << "Enter PRN: ";
    cin >> prn;

    Node* t = head;
    while (t) {
        if (t->prn == prn) {
            cout << "FOUND → " << t->name << ", " << t->company << ", CGPA=" << t->cgpa << endl;
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void updateRecord() {
    int prn;
    cout << "Enter PRN: ";
    cin >> prn;

    Node* t = head;
    while (t) {
        if (t->prn == prn) {
            cout << "Enter new Name CGPA Company: ";
            cin >> t->name >> t->cgpa >> t->company;
            cout << "Updated.\n";
            return;
        }
        t = t->next;
    }
    cout << "Not Found.\n";
}

void deleteRecord() {
    if (!head) return;

    int prn;
    cout << "Enter PRN: ";
    cin >> prn;

    if (head->prn == prn) {
        Node* d = head;
        head = head->next;
        delete d;
        cout << "Deleted.\n";
        return;
    }

    Node* t = head;
    while (t->next && t->next->prn != prn)
        t = t->next;

    if (t->next) {
        Node* d = t->next;
        t->next = d->next;
        delete d;
        cout << "Deleted.\n";
    } else cout << "Not Found.\n";
}

void sortRecords() {
    if (!head) return;

    for (Node* i = head; i; i = i->next)
        for (Node* j = i->next; j; j = j->next)
            if (i->prn > j->prn)
                swap(i->prn, j->prn), swap(i->name, j->name),
                swap(i->cgpa, j->cgpa), swap(i->company, j->company);
    cout << "Sorted.\n";
}

int main() {
    int ch;
    do {
        cout << "\n--- Placement System ---\n";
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
---------------- SAMPLE INPUT ----------------
1
101 Shivam 9.2 TCS
1
56 Rutuja 8.9 Infosys
5

------------- SAMPLE OUTPUT ------------------
PRN  Name   CGPA  Company
101  Shivam 9.2   TCS
56   Rutuja 8.9   Infosys
*/
