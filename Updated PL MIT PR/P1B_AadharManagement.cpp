#include <iostream>
using namespace std;

struct Aadhar {
    long long no;
    string name, addr;
};

int main() {
    Aadhar a[100];
    int n = 0, ch;

    cout << "========== AADHAR MANAGEMENT SYSTEM ==========" << endl;

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Insert Aadhar Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Update Record by Aadhar Number\n";
        cout << "4. Delete Record by Aadhar Number\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;

        if (ch == 1) {
            cout << "\n--- Insert Aadhar Record ---\n";
            cout << "Enter Aadhar Number: ";
            cin >> a[n].no;
            cout << "Enter Name: ";
            cin >> a[n].name;
            cout << "Enter Address: ";
            cin >> a[n].addr;

            n++;
            cout << "✔ Record Added Successfully\n";
        }

        else if (ch == 2) {
            cout << "\n--- Aadhar Records ---\n";
            if (n == 0) {
                cout << "No records found.\n";
            } else {
                for (int i = 0; i < n; i++)
                    cout << "Aadhar: " << a[i].no
                         << " | Name: " << a[i].name
                         << " | Address: " << a[i].addr << endl;
            }
        }

        else if (ch == 3) {
            cout << "\nEnter Aadhar Number to Update: ";
            long long x;
            cin >> x;

            bool found = false;
            for (int i = 0; i < n; i++) {
                if (a[i].no == x) {
                    found = true;
                    cout << "Enter New Name: ";
                    cin >> a[i].name;
                    cout << "Enter New Address: ";
                    cin >> a[i].addr;

                    cout << "✔ Record Updated Successfully\n";
                    break;
                }
            }
            if (!found) cout << "✖ Aadhar Number Not Found.\n";
        }

        else if (ch == 4) {
            cout << "\nEnter Aadhar Number to Delete: ";
            long long x;
            cin >> x;

            bool found = false;
            for (int i = 0; i < n; i++) {
                if (a[i].no == x) {
                    found = true;

                    for (int j = i; j < n - 1; j++)
                        a[j] = a[j + 1];

                    n--;
                    cout << "✔ Record Deleted Successfully\n";
                    break;
                }
            }
            if (!found) cout << "✖ Aadhar Number Not Found.\n";
        }

        else if (ch == 5) {
            cout << "\nExiting... Thank You!\n";
        }

        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (ch != 5);

    return 0;
}



/*
=====================================================
            SAMPLE INPUT / OUTPUT
=====================================================

========== AADHAR MANAGEMENT SYSTEM ==========

----- MENU -----
1. Insert Aadhar Record
2. Display All Records
3. Update Record by Aadhar Number
4. Delete Record by Aadhar Number
5. Exit
Enter your choice: 1

--- Insert Aadhar Record ---
Enter Aadhar Number: 123456789012
Enter Name: Rahul
Enter Address: Pune
✔ Record Added Successfully


----- MENU -----
Enter your choice: 1

--- Insert Aadhar Record ---
Enter Aadhar Number: 987654321098
Enter Name: Priya
Enter Address: Mumbai
✔ Record Added Successfully


----- MENU -----
Enter your choice: 2

--- Aadhar Records ---
Aadhar: 123456789012 | Name: Rahul | Address: Pune
Aadhar: 987654321098 | Name: Priya | Address: Mumbai


----- MENU -----
Enter your choice: 3
Enter Aadhar Number to Update: 987654321098
Enter New Name: Pooja
Enter New Address: Thane
✔ Record Updated Successfully


----- MENU -----
Enter your choice: 4
Enter Aadhar Number to Delete: 123456789012
✔ Record Deleted Successfully


----- MENU -----
Enter your choice: 5
Exiting... Thank You!

=====================================================
*/
