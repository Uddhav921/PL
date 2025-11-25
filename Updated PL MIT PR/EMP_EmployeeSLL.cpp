#include <iostream>
using namespace std;

struct Emp {
    int id;
    string name;
    string desig;
    string section;
    double salary;
    Emp* next;
    Emp(int i,string n,string d,string s,double sal):id(i),name(n),desig(d),section(s),salary(sal),next(nullptr){}
};

Emp* headE = nullptr;

void insertBeginning() {
    int id; string name, desig, section; double sal;
    cout<<"Enter id name designation section salary: ";
    cin>>id>>name>>desig>>section>>sal;
    Emp* node = new Emp(id,name,desig,section,sal);
    node->next = headE;
    headE = node;
    cout<<"Inserted at beginning.\n";
}

void insertEnd() {
    int id; string name, desig, section; double sal;
    cout<<"Enter id name designation section salary: ";
    cin>>id>>name>>desig>>section>>sal;
    Emp* node = new Emp(id,name,desig,section,sal);
    if(!headE) { headE = node; cout<<"Inserted at end.\n"; return; }
    Emp* t = headE;
    while(t->next) t = t->next;
    t->next = node;
    cout<<"Inserted at end.\n";
}

void displayEmp() {
    if(!headE) { cout<<"No records.\n"; return; }
    cout<<"ID\tName\tDesig\tSection\tSalary\n";
    Emp* t = headE;
    while(t) {
        cout<<t->id<<"\t"<<t->name<<"\t"<<t->desig<<"\t"<<t->section<<"\t"<<t->salary<<"\n";
        t = t->next;
    }
}

void deleteById() {
    if(!headE) { cout<<"No records.\n"; return; }
    int id; cout<<"Enter id to delete: "; cin>>id;
    if(headE->id==id) { Emp* d=headE; headE=headE->next; delete d; cout<<"Deleted.\n"; return; }
    Emp* t = headE;
    while(t->next && t->next->id != id) t = t->next;
    if(t->next) { Emp* d = t->next; t->next = d->next; delete d; cout<<"Deleted.\n"; }
    else cout<<"ID not found.\n";
}

int main(){
    int ch;
    do {
        cout<<"\n---- Employee SLL ----\n";
        cout<<"1.Insert at Beginning\n2.Insert at End\n3.Display All\n4.Delete by ID\n5.Exit\nChoice: ";
        cin>>ch;
        switch(ch){
            case 1: insertBeginning(); break;
            case 2: insertEnd(); break;
            case 3: displayEmp(); break;
            case 4: deleteById(); break;
            case 5: cout<<"Exiting...\n"; break;
            default: cout<<"Invalid\n";
        }
    } while(ch!=5);
    return 0;
}

/*
SAMPLE RUN (user input after prompts)
1
101 Alice Manager HR 55000
2
102 Bob Engineer IT 42000
3
Display shows:
ID  Name  Desig  Section  Salary
101 Alice Manager HR 55000
102 Bob   Engineer IT 42000
4
Enter id to delete: 101
3
Displays only Bob
*/
