# DSA Lab 12

## Overview
This repository contains the implementations of AVL Trees and Graph algorithms using C++.

Both tasks demonstrate the application of fundamental data structures and algorithms, including tree balancing, graph traversal, and cycle detection.

## Task 1: AVL Trees

Implemented an AVL Tree that automatically maintains its balance after insertions and deletions.

### Features
- Insert multiple elements into the AVL Tree
- Automatically rebalance the tree using rotations
- Display the tree after every insertion
- Find the top K elements based on the selected criterion
- Support maximum, minimum, and sum-based queries
- Delete the selected top K elements
- Display the updated tree after every deletion
- Handle duplicate elements using frequency counts

### AVL Rotations
- Left-Left (LL)
- Right-Right (RR)
- Left-Right (LR)
- Right-Left (RL)

## Task 2: Graph Construction, Traversal and Cycle Detection

Implemented an undirected graph using an adjacency list representation.

### Features
- Construct a graph using an adjacency list
- Display the adjacency list
- Perform Breadth-First Search (BFS)
- Perform Depth-First Search (DFS)
- Accept a user-defined starting vertex
- Detect cycles using DFS
- Check all connected components for cycles

## Technologies Used
- C++
- iostream library
- Pointers and dynamic memory allocation
- Recursion
- Linked lists
- Trees and Graphs

## Compilation and Execution

Compile Task 1:

```bash
g++ -std=c++17 avl_trees.cpp -o avl_trees
./avl_trees
```

Compile Task 2:

```bash
g++ -std=c++17 graphs.cpp -o graphs
./graphs
```

## Repository Structure

```text
DSA-Lab12/
├── avl_trees.cpp
├── graphs.cpp
├── .gitignore
└── README.md
```

## Note
Both implementations use manually constructed data structures without relying on STL containers. User input is used to perform operations dynamically.
