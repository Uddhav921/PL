#include <iostream>
using namespace std;

struct Node {
    string flavour;
    int qty;
    Node* next;
    Node(string f,int q):flavour(f),qty(q),next(nullptr){}
};

const int SIZE = 7; // small prime for demo

Node* table[SIZE];

int hashFn(const string &s){
    int sum=0; for(char c:s) sum += c;
    return sum % SIZE;
}

void insertFlavour(string f, int q){
    int idx = hashFn(f);
    Node* n = new Node(f,q);
    if(!table[idx]) table[idx]=n;
    else { Node* t=table[idx]; while(t->next) t=t->next; t->next = n; }
    cout<<"Inserted "<<f<<" qty "<<q<<" at index "<<idx<<"\n";
}

void displayTable(){
    cout<<"\nHash Table (Separate Chaining):\n";
    for(int i=0;i<SIZE;i++){
        cout<<i<<" : ";
        Node* t = table[i];
        while(t){ cout<<"["<<t->flavour<<":"<<t->qty<<"] -> "; t=t->next; }
        cout<<"NULL\n";
    }
}

int main(){
    for(int i=0;i<SIZE;i++) table[i]=nullptr;
    int n; cout<<"How many flavours to insert? "; cin>>n;
    for(int i=0;i<n;i++){
        string f; int q;
        cout<<"Enter flavour name and qty: "; cin>>f>>q;
        insertFlavour(f,q);
    }
    displayTable();
    return 0;
}

/*
SAMPLE:
n=4
cola 10
pepsi 12
limca 8
fanta 7

Displays chains at indices depending on hash
*/
