#include <iostream>
#include <cstring>
using namespace std;

const int MAX = 100;

// Student structure
struct Student {
    char name[50];
    int marks;
};

// Swap two student records
void swapStudents(Student& a, Student& b) {
    Student temp = a;
    a = b;
    b = temp;
}

// Display student records
void displayStudents(Student students[], int n) {
    cout << "\nName\t\tMarks\n";
    cout << "--------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << students[i].name << "\t\t" << students[i].marks << endl;
    }
}

// Copy original array
void copyStudents(Student source[], Student destination[], int n) {
    for (int i = 0; i < n; i++) {
        destination[i] = source[i];
    }
}

// Bubble Sort - Descending Order
void bubbleSort(Student students[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;

            if (students[j].marks < students[j + 1].marks) {
                swapStudents(students[j], students[j + 1]);
                swaps++;
                swapped = true;
            }
        }

        if (!swapped)
            break;
    }
}

// Selection Sort - Descending Order
void selectionSort(Student students[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {
            comparisons++;

            if (students[j].marks > students[maxIndex].marks) {
                maxIndex = j;
            }
        }

        if (maxIndex != i) {
            swapStudents(students[i], students[maxIndex]);
            swaps++;
        }
    }
}

// Insertion Sort - Descending Order
void insertionSort(Student students[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 1; i < n; i++) {
        int j = i;

        while (j > 0) {
            comparisons++;

            if (students[j - 1].marks < students[j].marks) {
                swapStudents(students[j - 1], students[j]);
                swaps++;
                j--;
            }
            else {
                break;
            }
        }
    }
}

// Display sorting statistics
void displayStatistics(const char algorithm[], int comparisons, int swaps) {
    cout << "\n" << algorithm << " Statistics:\n";
    cout << "Total Comparisons: " << comparisons << endl;
    cout << "Total Swaps: " << swaps << endl;
}

int main() {
    int n;

    Student original[MAX];
    Student bubble[MAX];
    Student selection[MAX];
    Student insertion[MAX];

    cout << "Enter number of students: ";
    cin >> n;

    if (n < 1 || n > MAX) {
        cout << "Invalid number of students\n";
        return 1;
    }

    // Input student records
    for (int i = 0; i < n; i++) {
        cout << "\nEnter name of student " << i + 1 << ": ";
        cin >> ws;
        cin.getline(original[i].name, 50);

        cout << "Enter marks: ";
        cin >> original[i].marks;
    }

    // Display original list
    cout << "\n========== ORIGINAL STUDENT LIST ==========\n";
    displayStudents(original, n);

    // Create three independent copies
    copyStudents(original, bubble, n);
    copyStudents(original, selection, n);
    copyStudents(original, insertion, n);

    int comparisons, swaps;

    // Bubble Sort
    bubbleSort(bubble, n, comparisons, swaps);

    cout << "\n========== BUBBLE SORT ==========\n";
    displayStudents(bubble, n);
    displayStatistics("Bubble Sort", comparisons, swaps);

    int bubbleComparisons = comparisons;
    int bubbleSwaps = swaps;

    // Selection Sort
    selectionSort(selection, n, comparisons, swaps);

    cout << "\n========== SELECTION SORT ==========\n";
    displayStudents(selection, n);
    displayStatistics("Selection Sort", comparisons, swaps);

    int selectionComparisons = comparisons;
    int selectionSwaps = swaps;

    // Insertion Sort
    insertionSort(insertion, n, comparisons, swaps);

    cout << "\n========== INSERTION SORT ==========\n";
    displayStudents(insertion, n);
    displayStatistics("Insertion Sort", comparisons, swaps);

    int insertionComparisons = comparisons;
    int insertionSwaps = swaps;

    // Comparative conclusion
    cout << "\n========== COMPARATIVE ANALYSIS ==========\n";

    cout << "Least Swaps: ";

    if (bubbleSwaps <= selectionSwaps &&
        bubbleSwaps <= insertionSwaps)
        cout << "Bubble Sort";
    else if (selectionSwaps <= insertionSwaps)
        cout << "Selection Sort";
    else
        cout << "Insertion Sort";

    cout << endl;

    cout << "Largest Comparisons: ";

    if (bubbleComparisons >= selectionComparisons &&
        bubbleComparisons >= insertionComparisons)
        cout << "Bubble Sort";
    else if (selectionComparisons >= insertionComparisons)
        cout << "Selection Sort";
    else
        cout << "Insertion Sort";

    cout << endl;

    cout << "Preferred for Small N: Insertion Sort\n";

    return 0;
}