#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Student {
    int roll;
    string name;
    float sgpa;
    string dept;
};

// ---------- PRINT FUNCTION ----------
void print(Student s)
{
    cout << "Roll: " << s.roll
         << " | Name: " << s.name
         << " | SGPA: " << s.sgpa
         << " | Dept: " << s.dept << endl;
}

// ---------- SAMPLE DATABASE ----------
vector<Student> db = {
    {1,"Amit",8.2,"COMP"}, {2,"Neha",9.1,"ENTC"}, {3,"Rohan",7.5,"COMP"},
    {4,"Sneha",8.9,"MECH"}, {5,"Kiran",9.5,"COMP"}, {6,"Pooja",8.1,"CIVIL"},
    {7,"Vikas",7.9,"COMP"}, {8,"Mansi",9.8,"ENTC"}, {9,"Gaurav",6.9,"COMP"},
    {10,"Siya",8.4,"IT"}, {11,"Aarya",9.0,"COMP"}, {12,"Rutuja",7.8,"MECH"},
    {13,"Aditya",8.7,"COMP"}, {14,"Tanvi",9.6,"ENTC"}, {15,"Rahul",7.1,"IT"}
};

// ------------------------------------------------------------
// A) BUBBLE SORT – SORT BY ROLL NUMBER
// ------------------------------------------------------------
void bubbleSortRoll(vector<Student> &a)
{
    int n = a.size();
    for(int i=0;i<n-1;i++)
        for(int j=0;j<n-i-1;j++)
            if(a[j].roll > a[j+1].roll)
                swap(a[j], a[j+1]);
}

// ------------------------------------------------------------
// B) INSERTION SORT – SORT BY NAME
// ------------------------------------------------------------
void insertionSortName(vector<Student> &a)
{
    for(int i=1;i<a.size();i++){
        Student key = a[i];
        int j = i-1;
        while(j>=0 && a[j].name > key.name){
            a[j+1] = a[j];
            j--;
        }
        a[j+1] = key;
    }
}

// ------------------------------------------------------------
// C) QUICK SORT – SORT BY SGPA (TOPPERS)
// ------------------------------------------------------------
int partition(vector<Student> &a, int low, int high)
{
    float pivot = a[high].sgpa;
    int i = low-1;
    for(int j=low;j<high;j++){
        if(a[j].sgpa > pivot){
            i++;
            swap(a[i], a[j]);
        }
    }
    swap(a[i+1], a[high]);
    return i+1;
}

void quickSort(vector<Student> &a, int low, int high)
{
    if(low < high){
        int pi = partition(a, low, high);
        quickSort(a, low, pi-1);
        quickSort(a, pi+1, high);
    }
}

// ------------------------------------------------------------
// D) LINEAR SEARCH – FIND STUDENTS WITH GIVEN SGPA
// ------------------------------------------------------------
void linearSearchSGPA(float key)
{
    bool found = false;
    for(auto &s : db){
        if(s.sgpa == key){
            print(s);
            found = true;
        }
    }
    if(!found)
        cout << "No student found with SGPA " << key << endl;
}

// ------------------------------------------------------------
// E) BINARY SEARCH – STUDENT NAME (NO RECURSION)
// ------------------------------------------------------------
int binarySearchName(vector<Student> &a, string key)
{
    int low = 0, high = a.size()-1;
    while(low <= high)
    {
        int mid = (low + high) / 2;
        if(a[mid].name == key) return mid;
        else if(a[mid].name < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// ------------------------------------------------------------
// F) FIBONACCI SEARCH – CHECK IF STUDENT IN COMP DEPT
// ------------------------------------------------------------
int fibonacciSearch(vector<Student> &a, string keyDept)
{
    int n = a.size();
    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;

    while(fib < n){
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    int offset = -1;

    while(fib > 1){
        int i = min(offset + fib2, n-1);

        if(a[i].dept < keyDept){
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }
        else if(a[i].dept > keyDept){
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }
        else return i;
    }

    if(fib1 && a[offset+1].dept == keyDept)
        return offset+1;

    return -1;
}

// ------------------------------------------------------------
// MAIN MENU
// ------------------------------------------------------------
int main()
{
    int ch;

    do {
        cout << "\n=========== STUDENT DATABASE MENU ===========\n";
        cout << "1. Bubble Sort by Roll Number\n";
        cout << "2. Insertion Sort by Name\n";
        cout << "3. Quick Sort – Top 10 Toppers\n";
        cout << "4. Linear Search – By SGPA\n";
        cout << "5. Binary Search – By Name\n";
        cout << "6. Fibonacci Search – COMP Dept Check\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        vector<Student> temp = db; // copy database for operations

        switch(ch){
            case 1:
                bubbleSortRoll(temp);
                for(auto &s : temp) print(s);
                break;

            case 2:
                insertionSortName(temp);
                for(auto &s : temp) print(s);
                break;

            case 3:
                quickSort(temp, 0, temp.size()-1);
                cout << "Top 10 Toppers:\n";
                for(int i=0;i<10;i++) print(temp[i]);
                break;

            case 4:
            {
                float key;
                cout << "Enter SGPA to search: ";
                cin >> key;
                linearSearchSGPA(key);
                break;
            }

            case 5:
            {
                insertionSortName(temp); // binary search requires sorted data
                string name;
                cout << "Enter name: ";
                cin >> name;
                int pos = binarySearchName(temp, name);
                if(pos != -1) print(temp[pos]);
                else cout << "Student not found.\n";
                break;
            }

            case 6:
            {
                string dept = "COMP";
                insertionSortName(temp); // fib search requires sorted order
                int pos = fibonacciSearch(temp, dept);
                if(pos != -1)
                    cout << "Student belongs to COMP dept: " << temp[pos].name << endl;
                else
                    cout << "No COMP student found.\n";
                break;
            }

            case 7:
                cout << "Exiting...\n";
                break;

            default: 
                cout << "Invalid choice.\n";
        }

    } while(ch != 7);

    return 0;
}
