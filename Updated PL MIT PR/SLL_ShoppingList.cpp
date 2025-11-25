#include <iostream>
using namespace std;

struct Item { string name; Item* next; Item(string s):name(s),next(nullptr){} };
Item* headS=nullptr;

void buildInitial(){
    cout<<"Enter 10 items (single-word names):\n";
    Item* tail=nullptr;
    for(int i=0;i<10;i++){ string s; cin>>s; Item* n=new Item(s); if(!headS) headS=tail=n; else { tail->next=n; tail=n; } }
}

void displayList(){ if(!headS){ cout<<"Empty\n"; return;} Item* t=headS; cout<<"Shopping list: "; while(t){ cout<<t->name<<" "; t=t->next; } cout<<"\n"; }

void insertAtPos(){
    int pos; string nm; cout<<"Enter item name and position(1-based): "; cin>>nm>>pos;
    Item* n=new Item(nm);
    if(pos<=1 || !headS){ n->next=headS; headS=n; cout<<"Inserted.\n"; return; }
    Item* t=headS; int i=1;
    while(t->next && i<pos-1){ t=t->next; i++; }
    n->next = t->next; t->next = n; cout<<"Inserted.\n";
}

void deleteItem(){
    string nm; cout<<"Enter item name to delete: "; cin>>nm;
    if(!headS){ cout<<"Empty\n"; return; }
    if(headS->name==nm){ Item* d=headS; headS=headS->next; delete d; cout<<"Deleted.\n"; return; }
    Item* t=headS;
    while(t->next && t->next->name!=nm) t=t->next;
    if(t->next){ Item* d=t->next; t->next=d->next; delete d; cout<<"Deleted.\n"; } else cout<<"Not found\n";
}

int main(){
    buildInitial();
    int ch;
    do{
        cout<<"\n1.Insert at position\n2.Display\n3.Delete item\n4.Exit\nChoice: "; cin>>ch;
        switch(ch){ case 1: insertAtPos(); break; case 2: displayList(); break; case 3: deleteItem(); break; case 4: cout<<"Exit\n"; break; default: cout<<"Invalid\n"; }
    } while(ch!=4);
    return 0;
}

/*
SAMPLE:
Enter 10 items: milk bread eggs chips rice oil soap toothpast sugar salt
Display -> list
Insert jam pos3 -> jam inserted
Delete oil -> deleted
*/
