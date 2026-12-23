
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

Node* topNode = nullptr;

void push(int value) {
    Node* newNode = new Node(value);
    newNode->next = topNode;
    topNode = newNode;

    cout << value << " pushed into stack.\n";
}

void pop() {
    if (topNode == nullptr) {
        cout << "Stack Underflow!\n";
        return;
    }

    Node* temp = topNode;
    cout << "Popped element: " << temp->data << endl;

    topNode = topNode->next;
    delete temp;
}

void display() {
    if (topNode == nullptr) {
        cout << "Stack is empty.\n";
        return;
    }

    cout << "Stack elements (top to bottom): ";

    Node* current = topNode;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void clearStack() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
}

int main() {
    int choice, value;

    do {
        cout << "\n1. Push\n2. Pop\n3. Display\n4. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            clearStack();
            return 1;
        }

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                if (!(cin >> value)) {
                    clearStack();
                    return 1;
                }
                push(value);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    clearStack();
    return 0;
}
