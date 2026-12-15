#include <iostream>
using namespace std;

// Swap two complete columns
void swapColumns(int arr[][100], int rows, int col1, int col2) {
    for (int i = 0; i < rows; i++) {
        int temp = arr[i][col1];
        arr[i][col1] = arr[i][col2];
        arr[i][col2] = temp;
    }
}

// Sort columns using Selection Sort
void sortColumns(int arr[][100], int rows, int cols,
                 int selectedRow, int order) {

    for (int i = 0; i < cols - 1; i++) {
        int selected = i;

        for (int j = i + 1; j < cols; j++) {

            if (order == 1) {
                if (arr[selectedRow][j] < arr[selectedRow][selected])
                    selected = j;
            }
            else {
                if (arr[selectedRow][j] > arr[selectedRow][selected])
                    selected = j;
            }
        }

        if (selected != i)
            swapColumns(arr, rows, i, selected);
    }
}

// Display matrix
void displayMatrix(int arr[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        cout << "  ";

        for (int j = 0; j < cols; j++)
            cout << arr[i][j] << "\t";

        cout << endl;
    }
}

int main() {
    int rows, cols;
    int selectedRow, order;

    cout << "====================================\n";
    cout << "       2D ARRAY COLUMN SORTING       \n";
    cout << "====================================\n";

    cout << "\nEnter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (!cin || rows <= 0 || cols <= 0 || rows > 100 || cols > 100) {
        cout << "\nInvalid matrix dimensions!\n";
        return 1;
    }

    int arr[100][100];

    cout << "\nEnter matrix elements:\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (!(cin >> arr[i][j])) {
                cout << "\nInvalid matrix element!\n";
                return 1;
            }
        }
    }

    cout << "\n========== ORIGINAL MATRIX ==========\n";
    displayMatrix(arr, rows, cols);

    cout << "\nEnter row index for sorting (0 to "
         << rows - 1 << "): ";
    cin >> selectedRow;

    if (!cin || selectedRow < 0 || selectedRow >= rows) {
        cout << "\nInvalid row index!\n";
        return 1;
    }

    cout << "\nSelect sorting order:\n";
    cout << "1. Ascending\n";
    cout << "2. Descending\n";
    cout << "Enter choice: ";
    cin >> order;

    if (!cin || (order != 1 && order != 2)) {
        cout << "\nInvalid sorting choice!\n";
        return 1;
    }

    cout << "\nSorting columns based on Row "
         << selectedRow << "...\n";

    sortColumns(arr, rows, cols, selectedRow, order);

    cout << "\n========== SORTED MATRIX ==========\n";

    cout << "Sorting Order: "
         << (order == 1 ? "Ascending" : "Descending") << endl;

    cout << "Selected Row: " << selectedRow << endl;

    displayMatrix(arr, rows, cols);

    cout << "\n====================================\n";
    cout << "          SORTING COMPLETE          \n";
    cout << "====================================\n";

    return 0;
}