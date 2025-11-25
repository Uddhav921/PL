#include <iostream>
#include <stack>
using namespace std;

int eval(int a, int b, char op) {
    switch (op) {
        case '+': return a+b;
        case '-': return a-b;
        case '*': return a*b;
        case '/': return a/b;
    }
    return 0;
}

int evaluatePostfix(string post) {
    stack<int> st;

    for (char c : post) {
        if (isdigit(c)) {
            st.push(c - '0');
        }
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            st.push(eval(a, b, c));
        }
    }

    return st.top();
}

int main() {
    string postfix;
    cout << "Enter Postfix Expression (digits only): ";
    cin >> postfix;

    cout << "Result: " << evaluatePostfix(postfix) << endl;
    return 0;
}

/*
------------- SAMPLE INPUT / OUTPUT -------------

Enter Postfix Expression: 231*+9-
Step:
2 3 1 * + 9 -

Evaluation:
2 + (3 * 1) = 5
5 - 9 = -4

OUTPUT:
Result: -4

--------------------------------------------------
*/
