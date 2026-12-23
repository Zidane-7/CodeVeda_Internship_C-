#include <bits/stdc++.h>
using namespace std;

int main() {
    double num1, num2, result;
    char op;

    cout << "BASIC CALCULATOR" << endl;

    cout << "Enter first number: "<<endl;
    cin>>num1;
    cout << "Enter an operator (+, -, *, /): "<<endl;
    cin >> op;
    
    cout << "Enter second number: "<<endl;
    cin>>num2;

    switch (op) {
        case '+':
            result = num1 + num2;
            cout << "Result: " << result << endl;
            break;

        case '-':
            result = num1 - num2;
            cout << "Result: " << result << endl;
            break;

        case '*':
            result = num1 * num2;
            cout << "Result: " << result << endl;
            break;

        case '/':
            if (num2 == 0) {
                cout << "Error: Division by zero is not allowed."
                     << endl;
            } else {
                result = num1 / num2;
                cout << "Result: " << result << endl;
            }
            break;

        default:
            cout << "Error: Invalid operator." << endl;
    }

    return 0;
}
