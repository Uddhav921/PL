#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

bool isOperator(char c) {
    return (c=='+'||c=='-'||c=='*'||c=='/'||c=='^');
}

string prefixToInfix(string pre) {
    stack<string> st;
    reverse(pre.begin(), pre.end());

    for (char c : pre) {
        if (!isOperator(c)) {
            st.push(string(1, c));
        }
        else {
            string op1 = st.top(); st.pop();
            string op2 = st.top(); st.pop();
            string exp = "(" + op1 + " " + c + " " + op2 + ")";
            st.push(exp);
        }
    }
    return st.top();
}

int main() {
    string prefix;
    cout << "Enter Prefix Expression: ";
    cin >> prefix;

    cout << "Infix Expression: " << prefixToInfix(prefix) << endl;
    return 0;
}

/*
------------- SAMPLE INPUT / OUTPUT -------------

Enter Prefix Expression: *+AB-CD
Infix Expression: ((A + B) * (C - D))

--------------------------------------------------
*/
