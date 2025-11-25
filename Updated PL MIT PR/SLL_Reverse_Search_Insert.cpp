#include <iostream>
using namespace std;

struct Node {
    int data; Node* next;
    Node(int v):data(v),next(nullptr){}
};

Node* head = nullptr;

void insertAtPosition() {
    int pos, val;
    cout<<"Enter value and position (1-based): ";
    cin>>val>>pos;
    Node* node = new Node(val);
    if(pos<=1 || !head) { node->next = head; head = node; cout<<"Inserted.\n"; return;}
    Node* t=head; int i=1;
    while(t->next && i<pos-1){ t=t->next; i++; }
    node->next = t->next; t->next = node; cout<<"Inserted.\n";
}

void display() {
    if(!head){ cout<<"Empty\n"; return; }
    Node* t=head; cout<<"List: ";
    while(t){ cout<<t->data<<" "; t=t->next; } cout<<"\n";
}

void reverseList() {
    Node* prev=nullptr; Node* cur=head;
    while(cur){ Node* nxt=cur->next; cur->next=prev; prev=cur; cur=nxt; }
    head = prev; cout<<"Reversed.\n";
}

void searchNode() {
    int key; cout<<"Enter value to search: "; cin>>key;
    Node* t=head; int pos=1; bool found=false;
    while(t){ if(t->data==key){ cout<<"Found at position "<<pos<<"\n"; found=true; break;} t=t->next; pos++; }
    if(!found) cout<<"Not Found.\n";
}

int main(){
    int ch;
    do{
        cout<<"\n--- SLL Ops ---\n1.Insert at position\n2.Display\n3.Reverse List\n4.Search\n5.Exit\nChoice: ";
        cin>>ch;
        switch(ch){
            case 1: insertAtPosition(); break;
            case 2: display(); break;
            case 3: reverseList(); break;
            case 4: searchNode(); break;
            case 5: cout<<"Exit\n"; break;
            default: cout<<"Invalid\n";
        }
    } while(ch!=5);
    return 0;
}

/*
SAMPLE:
Insert 10 pos1
Insert 20 pos2
Insert 30 pos3
Display -> 10 20 30
Reverse -> Display -> 30 20 10
Search 20 -> Found at position 2
*/
