#include <iostream>
using namespace std;

struct Book {
    int id;
    string title, author;
};

int main() {
    Book b[100];
    int n = 0, ch;

    do {
        cout << "\n1.Add 2.Display 3.Update 4.Delete 5.Exit: ";
        cin >> ch;

        if (ch == 1) {
            cin >> b[n].id >> b[n].title >> b[n].author;
            n++;
        }
        else if (ch == 2) {
            for (int i = 0; i < n; i++)
                cout << b[i].id << " " << b[i].title << " " << b[i].author << endl;
        }
        else if (ch == 3) {
            int id; cin >> id;
            for (int i = 0; i < n; i++)
                if (b[i].id == id)
                    cin >> b[i].title >> b[i].author;
        }
        else if (ch == 4) {
            int id; cin >> id;
            for (int i = 0; i < n; i++)
                if (b[i].id == id) {
                    for (int j = i; j < n - 1; j++) b[j] = b[j + 1];
                    n--;
                }
        }
    } while (ch != 5);
}
