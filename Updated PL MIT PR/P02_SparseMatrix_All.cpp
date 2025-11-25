#include <iostream>
using namespace std;

// Read sparse matrix in triplet form
void readSparse(int s[][3]) {
    cout << "Enter rows cols nonzero: ";
    cin >> s[0][0] >> s[0][1] >> s[0][2];

    cout << "Enter row col value:\n";
    for (int i = 1; i <= s[0][2]; i++)
        cin >> s[i][0] >> s[i][1] >> s[i][2];
}

// Display sparse matrix
void display(int s[][3]) {
    cout << "Row Col Val\n";
    for (int i = 0; i <= s[0][2]; i++)
        cout << s[i][0] << "   " << s[i][1] << "   " << s[i][2] << endl;
}

// Normal transpose
void transpose(int s[][3], int t[][3]) {
    t[0][0] = s[0][1];
    t[0][1] = s[0][0];
    t[0][2] = s[0][2];

    int k = 1;
    for (int col = 0; col < s[0][1]; col++) {
        for (int i = 1; i <= s[0][2]; i++) {
            if (s[i][1] == col) {
                t[k][0] = s[i][1];
                t[k][1] = s[i][0];
                t[k][2] = s[i][2];
                k++;
            }
        }
    }
}

// Fast Transpose
void fastTranspose(int s[][3], int t[][3]) {
    int rows = s[0][0], cols = s[0][1], n = s[0][2];

    t[0][0] = cols;
    t[0][1] = rows;
    t[0][2] = n;

    int count[100] = {0};
    int pos[100];

    for (int i = 1; i <= n; i++)
        count[s[i][1]]++;

    pos[0] = 1;
    for (int i = 1; i < cols; i++)
        pos[i] = pos[i - 1] + count[i - 1];

    for (int i = 1; i <= n; i++) {
        int col = s[i][1];
        int p = pos[col]++;
        t[p][0] = s[i][1];
        t[p][1] = s[i][0];
        t[p][2] = s[i][2];
    }
}

// Add two sparse matrices
void add(int a[][3], int b[][3], int c[][3]) {
    if (a[0][0] != b[0][0] || a[0][1] != b[0][1]) {
        cout << "Addition Not Possible\n";
        return;
    }

    int i = 1, j = 1, k = 1;
    c[0][0] = a[0][0];
    c[0][1] = a[0][1];

    while (i <= a[0][2] && j <= b[0][2]) {
        if (a[i][0] < b[j][0] || (a[i][0] == b[j][0] && a[i][1] < b[j][1])) {
            c[k][0] = a[i][0];
            c[k][1] = a[i][1];
            c[k][2] = a[i][2];
            i++; k++;
        }
        else if (b[j][0] < a[i][0] || (b[j][0] == a[i][0] && b[j][1] < a[i][1])) {
            c[k][0] = b[j][0];
            c[k][1] = b[j][1];
            c[k][2] = b[j][2];
            j++; k++;
        }
        else {
            c[k][0] = a[i][0];
            c[k][1] = a[i][1];
            c[k][2] = a[i][2] + b[j][2];
            i++; j++; k++;
        }
    }

    while (i <= a[0][2]) {
        c[k][0] = a[i][0];
        c[k][1] = a[i][1];
        c[k][2] = a[i][2];
        i++; k++;
    }

    while (j <= b[0][2]) {
        c[k][0] = b[j][0];
        c[k][1] = b[j][1];
        c[k][2] = b[j][2];
        j++; k++;
    }

    c[0][2] = k - 1;
}

// Multiply two sparse matrices
void multiply(int a[][3], int b[][3], int c[][3]) {
    if (a[0][1] != b[0][0]) {
        cout << "Multiplication Not Possible!\n";
        return;
    }

    int r = a[0][0], c2 = b[0][1];
    int k = 1;

    c[0][0] = r;
    c[0][1] = c2;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c2; j++) {
            int sum = 0;

            for (int x = 1; x <= a[0][2]; x++) {
                if (a[x][0] == i) {
                    int colA = a[x][1];

                    for (int y = 1; y <= b[0][2]; y++) {
                        if (b[y][0] == colA && b[y][1] == j)
                            sum += a[x][2] * b[y][2];
                    }
                }
            }

            if (sum != 0) {
                c[k][0] = i;
                c[k][1] = j;
                c[k][2] = sum;
                k++;
            }
        }
    }
    c[0][2] = k - 1;
}

int main() {
    int A[100][3], B[100][3], T[100][3], FT[100][3], ADD[100][3], MUL[100][3];
    int choice;

    do {
        cout << "\n--- Sparse Matrix Menu ---\n";
        cout << "1.Read Matrix A\n2.Transpose A\n3.Fast Transpose A\n";
        cout << "4.Read Matrix B\n5.A + B\n6.A * B\n7.Exit\n";
        cin >> choice;

        if (choice == 1) readSparse(A);
        else if (choice == 2) { transpose(A, T); display(T); }
        else if (choice == 3) { fastTranspose(A, FT); display(FT); }
        else if (choice == 4) readSparse(B);
        else if (choice == 5) { add(A, B, ADD); display(ADD); }
        else if (choice == 6) { multiply(A, B, MUL); display(MUL); }

    } while (choice != 7);

    return 0;
}

/* -----------------------------------------------------------
   SAMPLE INPUT AND OUTPUT
-------------------------------------------------------------

Sample Input:
1
3 3 3
0 0 5
1 1 8
2 2 3
2

Sample Output (Transpose):
Row Col Val
3   3   3
0   0   5
1   1   8
2   2   3

--------------------------------------------------------------

Sample Input for Addition:
A:
3 3 2
0 1 4
2 2 5

B:
3 3 2
0 1 6
1 2 8

Output:
Row Col Val
3 3 3
0 1 10
1 2 8
2 2 5

--------------------------------------------------------------

Sample Input for Multiplication:
A:
2 2 2
0 0 2
1 1 3

B:
2 2 2
0 0 4
1 1 5

Output:
Row Col Val
2 2 2
0 0 8
1 1 15

--------------------------------------------------------------
*/
