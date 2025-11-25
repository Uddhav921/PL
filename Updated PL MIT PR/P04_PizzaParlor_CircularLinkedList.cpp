#include <iostream>
using namespace std;

struct Node {
    int orderID;
    Node* next;
};

class PizzaParlor {
    Node* front;
    Node* rear;
    int maxOrders;
    int count;

public:
    PizzaParlor(int m) {
        maxOrders = m;
        count = 0;
        front = rear = NULL;
    }

    // Place new order (enqueue)
    void placeOrder(int id) {
        if (count == maxOrders) {
            cout << "Order Queue Full! Cannot take more orders.\n";
            return;
        }

        Node* n = new Node;
        n->orderID = id;

        if (front == NULL) {  
            front = rear = n;
            n->next = n;       
        } 
        else {
            rear->next = n;
            n->next = front;
            rear = n;
        }
        count++;
        cout << "Order " << id << " placed.\n";
    }

    // Serve order (dequeue)
    void serveOrder() {
        if (front == NULL) {
            cout << "No orders to serve.\n";
            return;
        }

        cout << "Serving Order " << front->orderID << endl;

        if (front == rear) {  
            delete front;
            front = rear = NULL;
        } else {
            Node* temp = front;
            front = front->next;
            rear->next = front;
            delete temp;
        }
        count--;
    }

    // Display all pending orders
    void displayOrders() {
        if (front == NULL) {
            cout << "No pending orders.\n";
            return;
        }

        cout << "Pending Orders: ";
        Node* temp = front;
        do {
            cout << temp->orderID << " ";
            temp = temp->next;
        } while (temp != front);
        cout << endl;
    }
};

int main() {
    int m, choice, id;
    cout << "Enter maximum orders that can be accepted: ";
    cin >> m;

    PizzaParlor P(m);

    do {
        cout << "\n--- Pizza Parlor Menu ---\n";
        cout << "1. Place Order\n2. Serve Order\n3. Display Orders\n4. Exit\n";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter Order ID: ";
            cin >> id;
            P.placeOrder(id);
        }
        else if (choice == 2) {
            P.serveOrder();
        }
        else if (choice == 3) {
            P.displayOrders();
        }

    } while (choice != 4);

    return 0;
}

/*
---------------- SAMPLE INPUT / OUTPUT ----------------

Enter maximum orders that can be accepted: 3

--- Pizza Parlor Menu ---
1. Place Order
2. Serve Order
3. Display Orders
4. Exit
1
Enter Order ID: 101
Order 101 placed.

1
Enter Order ID: 102
Order 102 placed.

1
Enter Order ID: 103
Order 103 placed.

1
Enter Order ID: 104
Order Queue Full! Cannot take more orders.

3
Pending Orders: 101 102 103

2
Serving Order 101

3
Pending Orders: 102 103

2
Serving Order 102

2
Serving Order 103

2
No orders to serve.

---------------------------------------------------------
*/
