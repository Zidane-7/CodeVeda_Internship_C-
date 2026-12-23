
#include <iostream>
using namespace std;

const int MAX = 100;

int queueArr[MAX];
int frontIndex = 0;
int rearIndex = -1;
int count = 0;

void enqueue(int value) {
    if (count == MAX) {
        cout << "Queue Overflow!\n";
        return;
    }

    rearIndex = (rearIndex + 1) % MAX;
    queueArr[rearIndex] = value;
    count++;

    cout << value << " added to queue.\n";
}

void dequeue() {
    if (count == 0) {
        cout << "Queue Underflow!\n";
        return;
    }

    cout << "Removed element: " << queueArr[frontIndex] << endl;
    frontIndex = (frontIndex + 1) % MAX;
    count--;
}

void display() {
    if (count == 0) {
        cout << "Queue is empty.\n";
        return;
    }

    cout << "Queue elements (front to rear): ";

    for (int i = 0; i < count; i++)
        cout << queueArr[(frontIndex + i) % MAX] << " ";

    cout << endl;
}

int main() {
    int choice, value;

    do {
        cout << "\n1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) return 1;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                if (!(cin >> value)) return 1;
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

    return 0;
}
