
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

Node* frontNode = nullptr;
Node* rearNode = nullptr;

void enqueue(int value) {
    Node* newNode = new Node(value);

    if (rearNode == nullptr) {
        frontNode = rearNode = newNode;
    } else {
        rearNode->next = newNode;
        rearNode = newNode;
    }

    cout << value << " added to queue.\n";
}

void dequeue() {
    if (frontNode == nullptr) {
        cout << "Queue Underflow!\n";
        return;
    }

    Node* temp = frontNode;
    cout << "Removed element: " << temp->data << endl;

    frontNode = frontNode->next;

    if (frontNode == nullptr)
        rearNode = nullptr;

    delete temp;
}

void display() {
    if (frontNode == nullptr) {
        cout << "Queue is empty.\n";
        return;
    }

    cout << "Queue elements (front to rear): ";

    Node* current = frontNode;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void clearQueue() {
    while (frontNode != nullptr) {
        Node* temp = frontNode;
        frontNode = frontNode->next;
        delete temp;
    }

    rearNode = nullptr;
}

int main() {
    int choice, value;

    do {
        cout << "\n1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            clearQueue();
            return 1;
        }

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                if (!(cin >> value)) {
                    clearQueue();
                    return 1;
                }
                enqueue(value);
                break;

            case 2:
                dequeue();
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

    clearQueue();
    return 0;
}
