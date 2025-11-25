#include <iostream>
using namespace std;

struct Customer {
    int id;
    string name;
    string phone;
};

int main() {
    Customer c[100];
    int n = 0;
    int ch;

    cout << "=========== CUSTOMER MANAGEMENT SYSTEM ===========" << endl;

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Insert Customer\n";
        cout << "2. Display All Customers\n";
        cout << "3. Update Customer by ID\n";
        cout << "4. Delete Customer by ID\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;

        if (ch == 1) {   // INSERT
            cout << "\n--- Insert Customer ---\n";
            cout << "Enter Customer ID: ";
            cin >> c[n].id;
            cout << "Enter Name: ";
            cin >> c[n].name;
            cout << "Enter Phone: ";
            cin >> c[n].phone;

            cout << "✔ Customer Added Successfully\n";
            n++;
        }

        else if (ch == 2) {   // DISPLAY
            if (n == 0) {
                cout << "\nNo customers found.\n";
            } else {
                cout << "\n--- Customer List ---\n";
                for (int i = 0; i < n; i++) {
                    cout << "ID: " << c[i].id
                         << " | Name: " << c[i].name
                         << " | Phone: " << c[i].phone << endl;
                }
            }
        }

        else if (ch == 3) {   // UPDATE
            cout << "\nEnter Customer ID to Update: ";
            int id;
            cin >> id;

            bool found = false;
            for (int i = 0; i < n; i++) {
                if (c[i].id == id) {
                    found = true;
                    cout << "Enter New Name: ";
                    cin >> c[i].name;
                    cout << "Enter New Phone: ";
                    cin >> c[i].phone;

                    cout << "✔ Updated Successfully\n";
                    break;
                }
            }
            if (!found) cout << "✖ Customer Not Found.\n";
        }

        else if (ch == 4) {  // DELETE
            cout << "\nEnter Customer ID to Delete: ";
            int id;
            cin >> id;

            bool found = false;
            for (int i = 0; i < n; i++) {
                if (c[i].id == id) {
                    found = true;

                    for (int j = i; j < n - 1; j++)
                        c[j] = c[j + 1];

                    n--;
                    cout << "✔ Customer Deleted Successfully\n";
                    break;
                }
            }
            if (!found) cout << "✖ Customer Not Found.\n";
        }

        else if (ch == 5) {
            cout << "\nExiting... Thank you!\n";
        }

        else {
            cout << "Invalid choice, try again.\n";
        }

    } while (ch != 5);

    return 0;
}


/*
==========================================================
            SAMPLE INPUT / OUTPUT 
==========================================================

=========== CUSTOMER MANAGEMENT SYSTEM ===========

----- MENU -----
1. Insert Customer
2. Display All Customers
3. Update Customer by ID
4. Delete Customer by ID
5. Exit
Enter your choice: 1

--- Insert Customer ---
Enter Customer ID: 101
Enter Name: Raj
Enter Phone: 9876543210
✔ Customer Added Successfully


----- MENU -----
Enter your choice: 1

--- Insert Customer ---
Enter Customer ID: 102
Enter Name: Amit
Enter Phone: 9988776655
✔ Customer Added Successfully


----- MENU -----
Enter your choice: 2

--- Customer List ---
ID: 101 | Name: Raj | Phone: 9876543210
ID: 102 | Name: Amit | Phone: 9988776655


----- MENU -----
Enter your choice: 3
Enter Customer ID to Update: 102
Enter New Name: AmitK
Enter New Phone: 9000000000
✔ Updated Successfully


----- MENU -----
Enter your choice: 4
Enter Customer ID to Delete: 101
✔ Customer Deleted Successfully


----- MENU -----
Enter your choice: 5
Exiting... Thank you!

==========================================================
*/
