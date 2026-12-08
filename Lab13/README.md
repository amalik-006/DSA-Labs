# Lab 13 – Minimum Spanning Tree and Sorting Algorithms

## Task 1: Minimum Spanning Tree (MST)

Implemented two MST algorithms for a connected, weighted, undirected graph:

- **Prim's Algorithm:** Builds the MST by repeatedly selecting the minimum-weight edge connecting a visited vertex to an unvisited vertex
- **Kruskal's Algorithm:** Sorts edges by weight and selects edges that do not form a cycle using Disjoint Set Union (DSU)

### Features
- Adjacency list representation
- Displays MST edges and total cost for both algorithms
- Compares total costs and selected edges

## Task 2: Student Result Processing and Sorting

Implemented three sorting algorithms to arrange students in descending order of marks:

- Bubble Sort
- Selection Sort
- Insertion Sort

### Features
- Stores student names and marks using structures
- Displays original and sorted student records
- Counts comparisons and swaps
- Compares algorithm performance

## Files

| File | Description |
|---|---|
| `mst.cpp` | Prim's and Kruskal's MST implementations |
| `sorting.cpp` | Bubble, Selection and Insertion Sort implementations |

## Compilation and Execution

Compile Task 1:

```bash
g++ -std=c++17 mst.cpp -o mst
./mst
```

Compile Task 2:
```bash
g++ -std=c++17 sorting.cpp -o sorting
./sorting
```
