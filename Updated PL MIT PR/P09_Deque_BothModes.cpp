#include <iostream>
using namespace std;

#define MAX 10

class Deque {
    int arr[MAX];
    int front, rear;

public:
    Deque() {
        front = rear = -1;
    }

    bool isFull() {
        return (front == (rear + 1) % MAX);
    }

    bool isEmpty() {
        return (front == -1);
    }

    void insertFront(int x) {
        if (isFull()) {
            cout << "Deque FULL!\n";
            return;
        }

        if (front == -1)
            front = rear = 0;
        else
            front = (front - 1 + MAX) % MAX;

        arr[front] = x;
        cout << "Inserted at FRONT: " << x << endl;
    }

    void insertRear(int x) {
        if (isFull()) {
            cout << "Deque FULL!\n";
            return;
        }

        if (rear == -1)
            front = rear = 0;
        else
            rear = (rear + 1) % MAX;

        arr[rear] = x;
        cout << "Inserted at REAR: " << x << endl;
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque EMPTY!\n";
            return;
        }

        cout << "Deleted from FRONT: " << arr[front] << endl;

        if (front == rear)
            front = rear = -1;
        else
            front = (front + 1) % MAX;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque EMPTY!\n";
            return;
        }

        cout << "Deleted from REAR: " << arr[rear] << endl;

        if (front == rear)
            front = rear = -1;
        else
            rear = (rear - 1 + MAX) % MAX;
    }

    void display() {
        if (isEmpty()) {
            cout << "Deque EMPTY!\n";
            return;
        }

        cout << "Deque: ";
        int i = front;
        while (true) {
            cout << arr[i] << " ";
            if (i == rear) break;
            i = (i + 1) % MAX;
        }
        cout << endl;
    }
};

int main() {
    Deque dq;
    int mode, ch, x;

    cout << "Choose Deque Mode:\n";
    cout << "1. Input Restricted Deque (Insert only at Rear)\n";
    cout << "2. Output Restricted Deque (Delete only from Front)\n";
    cin >> mode;

    do {
        cout << "\n=========== MENU ===========\n";

        if (mode == 1) {
            cout << "INPUT RESTRICTED DEQUE\n";
            cout << "1. Insert at Rear\n";
            cout << "2. Delete from Front\n";
            cout << "3. Delete from Rear\n";
            cout << "4. Display Deque\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> ch;

            switch (ch) {
                case 1: cout << "Enter value: "; cin >> x; dq.insertRear(x); break;
                case 2: dq.deleteFront(); break;
                case 3: dq.deleteRear(); break;
                case 4: dq.display(); break;
            }
        }

        else if (mode == 2) {
            cout << "OUTPUT RESTRICTED DEQUE\n";
            cout << "1. Insert at Front\n";
            cout << "2. Insert at Rear\n";
            cout << "3. Delete from Front (only)\n";
            cout << "4. Display Deque\n";
            cout << "5. Exit\n";
            cout << "Enter choice: ";
            cin >> ch;

            switch (ch) {
                case 1: cout << "Enter value: "; cin >> x; dq.insertFront(x); break;
                case 2: cout << "Enter value: "; cin >> x; dq.insertRear(x); break;
                case 3: dq.deleteFront(); break;
                case 4: dq.display(); break;
            }
        }

    } while (ch != 5);

    return 0;
}

/*
================ SAMPLE RUN ================

Choose Deque Mode:
1
(Input Restricted)

=========== MENU ===========
INPUT RESTRICTED DEQUE
1.Insert at Rear
2.Delete from Front
3.Delete from Rear
4.Display
5.Exit
Enter choice: 1
Enter value: 10
Inserted at REAR: 10

=========== MENU ===========
4
Deque: 10

=========== MENU ===========
2
Deleted from FRONT: 10

=========== MENU ===========
4
Deque EMPTY!

--------------------------------------------

Choose Deque Mode:
2
(Output Restricted)

=========== MENU ===========
OUTPUT RESTRICTED DEQUE
1.Insert at Front
2.Insert at Rear
3.Delete from Front
4.Display
5.Exit
Enter choice: 1
Enter value: 40
Inserted at FRONT: 40

=========== MENU ===========
2
Enter value: 50
Inserted at REAR: 50

=========== MENU ===========
4
Deque: 40 50

=========== MENU ===========
3
Deleted from FRONT: 40

=========== MENU ===========
4
Deque: 50

*/
