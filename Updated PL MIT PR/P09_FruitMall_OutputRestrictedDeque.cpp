#include <iostream>
using namespace std;

#define MAXQ 20

class FruitDeque {
    string arr[MAXQ];
    int front, rear;
public:
    FruitDeque():front(-1),rear(-1){}
    bool isFull(){ return (front == (rear+1)%MAXQ); }
    bool isEmpty(){ return front==-1; }

    void insertFront(const string &s){
        if(isFull()){ cout<<"Inventory full!\n"; return; }
        if(front==-1){ front = rear = 0; arr[front]=s; }
        else { front = (front-1+MAXQ)%MAXQ; arr[front]=s; }
        cout<<"Inserted at front: "<<s<<"\n";
    }
    void insertRear(const string &s){
        if(isFull()){ cout<<"Inventory full!\n"; return; }
        if(rear==-1){ front=rear=0; arr[rear]=s; }
        else { rear = (rear+1)%MAXQ; arr[rear]=s; }
        cout<<"Inserted at rear: "<<s<<"\n";
    }
    // Output restricted: only delete from front (sell)
    void deleteFront(){
        if(isEmpty()){ cout<<"No fruits.\n"; return; }
        cout<<"Sold: "<<arr[front]<<"\n";
        if(front==rear){ front=rear=-1; } else front = (front+1)%MAXQ;
    }
    void display(){
        if(isEmpty()){ cout<<"Empty\n"; return; }
        cout<<"Stock: ";
        int i=front;
        while(true){ cout<<arr[i]<<" "; if(i==rear) break; i=(i+1)%MAXQ; } cout<<"\n";
    }
};

int main(){
    FruitDeque dq;
    int ch; string s;
    do{
        cout<<"\n--- Fruit Mall Output-Restricted Deque ---\n";
        cout<<"1.Insert Front (new stock)\n2.Insert Rear (new stock)\n3.Sell (delete front)\n4.Display stock\n5.Exit\nChoice: "; cin>>ch;
        switch(ch){
            case 1: cout<<"Fruit name: "; cin>>s; dq.insertFront(s); break;
            case 2: cout<<"Fruit name: "; cin>>s; dq.insertRear(s); break;
            case 3: dq.deleteFront(); break;
            case 4: dq.display(); break;
            case 5: cout<<"Exit\n"; break;
            default: cout<<"Invalid\n";
        }
    } while(ch!=5);
    return 0;
}

/*
SAMPLE:
1 Mango -> Inserted front Mango
2 Apple -> Inserted rear Apple
4 Display -> Mango Apple
3 Sell -> Sold Mango
4 -> Apple
*/
