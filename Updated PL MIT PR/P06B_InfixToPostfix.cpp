#include <iostream>
#include <stack>
using namespace std;

int prec(char c) {
    if (c=='^') return 3;
    if (c=='*' || c=='/') return 2;
    if (c=='+' || c=='-') return 1;
    return 0;
}

string infixToPostfix(string infix) {
    stack<char> st;
    string post = "";

    for (char c : infix) {
        if (isalnum(c))
            post += c;
        else if (c=='(')
            st.push(c);
        else if (c==')') {
            while (!st.empty() && st.top()!='(') {
                post += st.top(); st.pop();
            }
            st.pop(); 
        }
        else {
            while (!st.empty() && prec(st.top()) >= prec(c)) {
                post += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        post += st.top();
        st.pop();
    }

    return post;
}

int main() {
    string infix;
    cout << "Enter Infix Expression: ";
    cin >> infix;

    cout << "Postfix Expression: " << infixToPostfix(infix) << endl;
    return 0;
}

/*
------------- SAMPLE INPUT / OUTPUT -------------

Enter Infix Expression: (A+B)*C
Postfix Expression: AB+C*

--------------------------------------------------
*/
