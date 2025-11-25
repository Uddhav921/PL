#include <iostream>
using namespace std;

struct DNode {
    int data; DNode* prev; DNode* next;
    DNode(int v):data(v),prev(nullptr),next(nullptr){}
};

DNode* headD = nullptr;

void insertEnd(int v){
    DNode* node=new DNode(v);
    if(!headD){ headD=node; return;}
    DNode* t=headD; while(t->next) t=t->next;
    t->next=node; node->prev=t;
}

void deleteValue(int v){
    if(!headD){ cout<<"Empty\n"; return;}
    DNode* t=headD;
    while(t && t->data!=v) t=t->next;
    if(!t){ cout<<"Not found\n"; return;}
    if(t==headD){ headD=headD->next; if(headD) headD->prev=nullptr; delete t; cout<<"Deleted\n"; return;}
    t->prev->next = t->next;
    if(t->next) t->next->prev = t->prev;
    delete t; cout<<"Deleted\n";
}

void displayDLL(){
    if(!headD){ cout<<"Empty\n"; return;}
    DNode* t=headD; cout<<"DLL: ";
    while(t){ cout<<t->data<<" "; t=t->next; } cout<<"\n";
}

int main(){
    int ch, v;
    do{
        cout<<"\n--- Doubly Linked List ---\n1.Insert End\n2.Delete value\n3.Display\n4.Exit\nChoice: "; cin>>ch;
        switch(ch){
            case 1: cout<<"Value: "; cin>>v; insertEnd(v); break;
            case 2: cout<<"Value to delete: "; cin>>v; deleteValue(v); break;
            case 3: displayDLL(); break;
            case 4: cout<<"Exit\n"; break;
            default: cout<<"Invalid\n";
        }
    } while(ch!=4);
    return 0;
}

/*
SAMPLE:
Insert 5,10,15 -> Display: 5 10 15
Delete 10 -> Display: 5 15
*/
