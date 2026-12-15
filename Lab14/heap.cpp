#include <iostream>
using namespace std;

// Swap two elements
void swapValues(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// Maintain the min-heap property
void minHeap(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest])
        smallest = left;

    if (right < n && arr[right] < arr[smallest])
        smallest = right;

    if (smallest != i) {
        swapValues(arr[i], arr[smallest]);
        minHeap(arr, n, smallest);
    }
}

// Maintain the max-heap property
void maxHeap(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swapValues(arr[i], arr[largest]);
        maxHeap(arr, n, largest);
    }
}

// Build a min-heap
void buildMinHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        minHeap(arr, n, i);
}

// Build a max-heap
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeap(arr, n, i);
}

// Display heap as a tree
void display(int arr[], int n) {
    cout << "\nHEAP TREE:\n";

    int level = 0;
    int index = 0;

    while (index < n) {
        int nodes = 1 << level;

        cout << "Level " << level << ": ";

        for (int j = 0; j < nodes && index < n; j++) {
            cout << arr[index] << "  ";
            index++;
        }
        cout << endl;
        level++;
    }

    cout << "\nARRAY FORM: \n";

    for (int i = 0; i < n; i++) {
        cout << "[" << i << "] " << arr[i] << "   ";
    }
    cout << "\nRoot Node: " << arr[0] << endl;
}

int main() {
    int n, choice;

    cout << "Enter number of elements: ";
    cin >> n;

    if (!cin || n <= 0) {
        cout << "Invalid array size" << endl;
        return 1;
    }

    int *arr = new int[n];

    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        if (!(cin >> arr[i])) {
            cout << "Invalid input" << endl;
            delete[] arr;
            return 1;
        }
    }

    cout << "\nChoose Heap Type:\n";
    cout << "1. Min-Heap\n";
    cout << "2. Max-Heap\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (!cin || (choice != 1 && choice != 2)) {
        cout << "Invalid choice" << endl;
        delete[] arr;
        return 1;
    }

    cout << "\nHEAP CONVERSION:\n";

    if (choice == 1) {
        buildMinHeap(arr, n);
        cout << "Heap Type: MIN-HEAP\n";
    }
    else {
        buildMaxHeap(arr, n);
        cout << "\nHeap Type: MAX-HEAP";
    }

    display(arr, n);

    delete[] arr;
    return 0;
}