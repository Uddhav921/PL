#include <iostream>
using namespace std;

struct Node{ int data; Node* next; Node(int v):data(v),next(nullptr){} };

Node* createListFromInput(int n){
    Node* head=nullptr; Node* tail=nullptr;
    cout<<"Enter "<<n<<" integers:\n";
    for(int i=0;i<n;i++){ int x; cin>>x; Node* t=new Node(x); if(!head) head=tail=t; else { tail->next=t; tail=t; } }
    return head;
}

void display(Node* h){
    if(!h){ cout<<"Empty\n"; return;}
    while(h){ cout<<h->data<<" "; h=h->next; } cout<<"\n";
}

Node* findCommon(Node* A, Node* B){
    Node* resHead = nullptr; Node* resTail=nullptr;
    for(Node* a=A; a; a=a->next){
        for(Node* b=B; b; b=b->next){
            if(a->data == b->data){
                // check not already in result to avoid duplicates
                bool exists=false;
                for(Node* r=resHead; r; r=r->next) if(r->data==a->data){ exists=true; break; }
                if(!exists){
                    Node* n=new Node(a->data);
                    if(!resHead) resHead = resTail = n;
                    else { resTail->next = n; resTail = n; }
                }
            }
        }
    }
    return resHead;
}

int main(){
    cout<<"List A size: "; int na; cin>>na; Node* A = createListFromInput(na);
    cout<<"List B size: "; int nb; cin>>nb; Node* B = createListFromInput(nb);
    cout<<"A: "; display(A);
    cout<<"B: "; display(B);
    Node* C = findCommon(A,B);
    cout<<"Common elements list: "; display(C);
    return 0;
}

/*
SAMPLE:
A size 5: 1 2 3 4 5
B size 6: 6 2 8 3 9 5
Output common: 2 3 5
*/
