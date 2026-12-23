
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Bubble Sort
void bubbleSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

// Partition function for Quick Sort
int partitionArray(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Quick Sort
void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pivotIndex = partitionArray(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

// Linear Search
int linearSearch(const vector<int>& arr, int key) {
    for (int i = 0; i < static_cast<int>(arr.size()); i++) {
        if (arr[i] == key)
            return i;
    }

    return -1;
}

// Binary Search (array must be sorted)
int binarySearch(const vector<int>& arr, int key) {
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

// Display array
void displayArray(const vector<int>& arr) {
    for (int value : arr)
        cout << value << " ";

    cout << endl;
}

int main() {
    int n;

    cout << "===== SORTING AND SEARCHING =====\n";
    cout << "Enter the number of elements (1-10000): ";

    if (!(cin >> n) || n < 1 || n > 10000) {
        cout << "Invalid array size.\n";
        return 1;
    }

    vector<int> arr(n);

    cout << "Enter " << n << " integers:\n";

    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input. Please enter integers only.\n";
            return 1;
        }
    }

    cout << "\nOriginal array: ";
    displayArray(arr);

    int choice;

    cout << "\nChoose a sorting algorithm:\n";
    cout << "1. Bubble Sort\n";
    cout << "2. Quick Sort\n";
    cout << "Enter choice: ";

    cin>>choice;

    if (choice != 1 && choice != 2) {
        cout << "Invalid sorting choice.\n";
        return 1;
    }

    vector<int> sortedArr = arr;

    if (choice == 1) {
        bubbleSort(sortedArr);
        cout << "\nSorted using Bubble Sort.\n";
    } else {
        quickSort(sortedArr, 0, n - 1);
        cout << "\nSorted using Quick Sort.\n";
    }

    cout << "Sorted array: ";
    displayArray(sortedArr);

    int key;

    cout << "\nEnter the value to search for: ";

    cin>>key;

    int searchChoice;

    cout << "\nChoose a searching algorithm:\n";
    cout << "1. Linear Search\n";
    cout << "2. Binary Search\n";
    cout << "Enter choice: ";

    if (!(cin >> searchChoice) ||
        (searchChoice != 1 && searchChoice != 2)) {
        cout << "Invalid searching choice.\n";
        return 1;
    }

    int index;

    if (searchChoice == 1) {
        index = linearSearch(arr, key);
        cout << "\nUsing Linear Search.\n";
    } else {
        index = binarySearch(sortedArr, key);
        cout << "\nUsing Binary Search.\n";
    }

    if (index != -1) {
        cout << "Value " << key << " found at index "
             << index << " (0-based).\n";
    } else {
        cout << "Value " << key << " was not found.\n";
    }

    return 0;
}
