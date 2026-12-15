# Lab 14 — Heaps and 2D Array Sorting

## Introduction

This lab focuses on implementing heap operations and manipulating two-dimensional arrays using fundamental data structure and algorithm concepts.

## Task 1 — Convert an Array into a Heap

**File:** `heap.cpp`

### Description
The program converts a user-provided integer array into either a Min-Heap or a Max-Heap.

### Approach
Bottom-up Heapify is used to build the heap in-place, starting from the last non-leaf node and moving towards the root.

### Features
- User-defined array size and elements
- Min-Heap construction
- Max-Heap construction
- Heap tree and array representation
- Root node identification

### Complexity Analysis

| Operation | Time Complexity |
|---|---|
| Individual Heapify | O(log n) |
| Building Heap | O(n) |
| Display | O(n) |

Auxiliary Space: O(log n) due to recursive Heapify.

## Task 2 — Sort a 2D Array Based on a Given Row

**File:** `sorting2d.cpp`

### Description
The program sorts the columns of a two-dimensional integer array according to the values in a user-selected row.

### Approach
Selection Sort is used to arrange columns in ascending or descending order. Complete columns are swapped to preserve their internal element arrangement.

### Features
- User-defined matrix dimensions and elements
- User-selected sorting row
- Ascending sorting
- Descending sorting
- Complete column swapping
- Matrix display before and after sorting

### Complexity Analysis

Let:
- r = Number of rows
- c = Number of columns

| Operation | Time Complexity |
|---|---|
| Selection Sort | O(c²) |
| Column Swapping | O(r) |
| Overall Sorting | O(r × c²) |

Auxiliary Space: O(1).

## Compilation and Execution

Compile Task 1:

```bash
g++ -Wall -Wextra -pedantic heap.cpp -o heap
./heap
```

Compile Task 2:

```bash
g++ -Wall -Wextra -pedantic sorting2d.cpp -o sorting2d
./sorting2d
```

## Tools Used

- C++
- GCC Compiler
- Ubuntu Environment
- Visual Studio Code

## Conclusion

Both tasks demonstrate the practical application of heap construction, array manipulation, sorting algorithms, and complexity analysis without relying on built-in heap libraries or STL containers.