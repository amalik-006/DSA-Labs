# DSA Lab 10

**Course:** Data Structures and Algorithms  
**Language:** C++  
**Repository:** DSA-Lab10

## Overview

This repository contains the implementations of three lab tasks demonstrating the practical application of fundamental data structures and algorithmic techniques in C++.

All data structures are implemented manually without using STL containers.

## Tasks

### Task 1: Smart Logistics Freight Convoy Partitioning

**Concepts:** Singly Linked List, Queue, Backtracking

Implements a logistics system that assigns containers to trucks while preserving their original conveyor order.

Features:
- Stores containers using a singly linked list
- Manages truck capacities using a manually implemented queue
- Uses backtracking to find a valid container distribution
- Applies pruning to eliminate impossible assignments
- Reports when the available truck capacity is insufficient

**Source file:** `Task1_SmartLogistics.cpp`

### Task 2: IDE Undo/Redo Macro Synthesizer

**Concepts:** Stack, Backtracking

Finds all valid sequences of atomic operations that transform an initial integer state into a specified target.

Features:
- Implements a stack to track selected operations
- Supports arithmetic operations
- Uses backtracking to explore possible operation sequences
- Enforces an operation budget
- Rejects invalid intermediate states and values exceeding the overflow bound

**Source file:** `Task2_UndoRedo.cpp`

### Task 3: Hierarchical Cloud Budget & Audit Path Finder

**Concepts:** Binary Search Tree, Backtracking

Implements a budget analysis system using a Binary Search Tree ordered by monthly service costs.

**Part A — Hierarchical Paths**
- Finds downward paths beginning at any node
- Identifies paths whose cumulative cost equals the target budget
- Uses backtracking to maintain the current path

**Part B — Bounded Subsets**
- Finds subsets of services whose combined costs equal the target
- Allows services from different branches of the tree
- Uses BST ordering to support pruning

**Source file:** `Task3_CloudBudget.cpp`

## Project Structure

```text
DSA-Lab10/
│
├── Task1_SmartLogistics.cpp
├── Task2_UndoRedo.cpp
├── Task3_CloudBudget.cpp
├── README.md
└── .gitignore
```

## Compilation and Execution

A C++ compiler such as `g++` is required.

Compile each task separately:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Task1_SmartLogistics.cpp -o task1

g++ -std=c++17 -Wall -Wextra -pedantic Task2_UndoRedo.cpp -o task2

g++ -std=c++17 -Wall -Wextra -pedantic Task3_CloudBudget.cpp -o task3
```

Run the programs:

```bash
./task1
./task2
./task3
```

## Implementation Notes

- Only the `<iostream>` header is used.
- Linked lists, queues, and stacks are implemented manually.
- Backtracking is used to explore possible solutions.
- Pruning is applied to reduce unnecessary recursive exploration.
- Task 3 assumes positive monthly service costs for its BST-based subset pruning.

## Author

**Adina Malik**  
BS Data Science  
NUST
