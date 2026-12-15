# DSA Assignment 4 – University/City Information and Navigation System

## Student Information

| Field | Details |
|---|---|
| Student Name | Syed Hashir Shah |
| University | University of Haripur |
| Department | Information Technology |
| Subject | Data Structures and Algorithms |
| Assignment | Assignment 4 |
| Roll Number | F24-0943 |
| Section | A |
| Programming Language | C++17 |

## Project Overview

The **University/City Information and Navigation System** is a menu-driven C++ console application that demonstrates hash tables, binary search trees, graphs, shortest-path search and topological sorting using a Haripur university/city scenario.

The program is organised into independent modules that can be run from one main menu:

- Hash tables for storing place names, with two collision-handling methods.
- A binary search tree built from personalized numeric keys.
- A seven-location city graph with BFS and DFS traversal.
- Dijkstra's shortest-path algorithm using a manually implemented binary min-heap.
- Topological sorting with cycle detection on a course-prerequisite graph.

## Project Objectives

- Implement a hash table using **separate chaining** and **linear probing** with a personalized hash function.
- Show hash calculations, collisions, deletions and load factors.
- Implement a binary search tree with insertion, search, deletion (including a node with two children), traversals, height, minimum and maximum.
- Represent a seven-location city map as an undirected weighted graph using an adjacency list.
- Traverse the graph with BFS and DFS from a personalized start vertex.
- Implement a binary min-heap manually and use it in Dijkstra's algorithm to find the shortest path to a personalized destination.
- Implement Kahn's topological sorting algorithm and demonstrate cycle detection.
- Handle invalid menu input and release dynamically allocated memory.

## Personalized Parameters

The project uses the personalized values for roll number `F24-0943`.

| Parameter | Value |
|---|---:|
| RR | 43 |
| T | 4 |
| U | 3 |
| Hash table size `m` | 14 |
| BST keys | 43, 56, 69, 82, 95, 8, 21, 34, 47, 60 |
| Graph start vertex | 1 (DHQ Hospital Haripur) |
| Graph destination vertex | 4 (Khalabat Township) |

`T` and `U` are displayed by the program as the assigned personalized values; the calculations below use `RR`.

### Hash Table Size

`m = 11 + (RR mod 5)`

`m = 11 + (43 mod 5) = 11 + 3 = 14`

### Hash Function

`h(key) = (ASCII Sum(key) + RR) mod m`

`h(key) = (ASCII Sum(key) + 43) mod 14`

`ASCII Sum(key)` is the sum of the ASCII codes of every character in the place name, including spaces.

### BST Keys

`key_i = (RR + 13 × i) mod 100`, for `i = 0` to `9`

`43, 56, 69, 82, 95, 8, 21, 34, 47, 60`

The keys are inserted in this order. Duplicate keys are ignored.

### Graph Start and Destination

`Start vertex = RR mod 7 = 43 mod 7 = 1`

`Destination vertex = (RR + 3) mod 7 = 46 mod 7 = 4`

## Technologies and Requirements

- **Language:** C++
- **Standard:** C++17
- **IDE:** Visual Studio Code
- **Compiler:** MinGW g++
- **Interface:** Console-based menu system

### Standard headers used

- `<iostream>` – Console input and output
- `<iomanip>` – Aligned output and `put_time` for the banner date and time
- `<string>` – Place names and text fields
- `<vector>` – Dynamic arrays (place list, adjacency lists, heap storage, distance and predecessor arrays)
- `<ctime>` – System date and time for the program banner
- `<sstream>` – Building the date/time text for the banner
- `<limits>` – Clearing the input buffer and representing "infinite" distance
- `<algorithm>` – `sort` (ordering each vertex's neighbours), `reverse` (path reconstruction) and `max` (tree height)

No external libraries are required.

### What is implemented manually

The hash tables (nodes and slot array), the binary search tree (nodes and recursive operations), the binary min-heap (sift-up and sift-down), the BFS queue and the Kahn's-algorithm queue (plain integer arrays) are all written by hand. The standard library is not used for hash tables, trees, priority queues or the graph algorithms themselves.

## Program Modules

### 1. Hash Table and Collision Handling

Ten place names are stored in two tables of size 14 so that both collision-handling methods can be compared.

| Place | ASCII Sum | Hash Index |
|---|---:|---:|
| Home of Syed Hashir Shah | 2134 | 7 |
| University of Haripur | 2098 | 13 |
| DHQ Hospital Haripur | 1852 | 5 |
| Haripur Main Bazaar | 1777 | 0 |
| Haripur Bus Stand | 1599 | 4 |
| Khalabat Township | 1684 | 5 |
| Khanpur Dam | 1035 | 0 |
| Tarbela Dam | 1005 | 12 |
| Haripur Railway Station | 2262 | 9 |
| Haripur Sports Complex | 2174 | 5 |

**Separate chaining** – each table index holds a linked list. A new key is inserted at the head of its bucket's list.

**Linear probing** – if the hashed slot is occupied, the next slots are checked in order (wrapping around the table) until an empty or deleted slot is found. Deletion marks a slot as `DELETED` so that later searches can continue past it. Each insertion reports the original hash index, the final index and the number of collisions.

Menu options:

1. Show ASCII sums and hash indices
2. Display the separate chaining table
3. Display the linear probing table
4. Search a place in both tables (exact name, case-sensitive)
5. Delete a place from both tables
6. Insert a new place in both tables (duplicates are rejected with a warning)
7. Show load factors

The load factor is `n / m`. For the initial ten keys it is `10 / 14 = 0.714`.

### 2. Binary Search Tree

The tree is built by inserting the ten personalized keys in order. Smaller keys go left and larger keys go right.

Menu options:

1. Display the tree sideways (the right subtree appears above its parent)
2. Display inorder, preorder and postorder traversals
3. Display the tree height (counted in edges)
4. Display the minimum and maximum keys
5. Search for a key
6. Delete the root key `43` and show the traversals afterwards
7. Insert another key
8. Delete a selected key

Deletion handles the three standard cases: a leaf, a node with one child, and a node with two children. For two children, the node is replaced by its **inorder successor** (the smallest key in its right subtree).

### 3. Graph – Adjacency List, BFS and DFS

The city map has seven locations (vertices) connected by twelve undirected weighted roads.

| Vertex | Location |
|---:|---|
| 0 | University of Haripur |
| 1 | DHQ Hospital Haripur |
| 2 | Haripur Main Bazaar |
| 3 | Haripur Bus Stand |
| 4 | Khalabat Township |
| 5 | Khanpur Dam |
| 6 | Tarbela Dam |

Each vertex's neighbours are sorted alphabetically by location name, so BFS and DFS always visit neighbours in a predictable order.

- **BFS** uses a visited array and a manually implemented array queue.
- **DFS** uses recursion and a visited array.

Both traversals start from the personalized start vertex `1`.

### 4. Dijkstra – Manual Binary Min-Heap

`BinaryMinHeap` stores `(distance, vertex)` pairs in an array-based binary heap and is written by hand:

- `insert()` adds an item at the end and moves it **up** while it is smaller than its parent.
- `extractMin()` removes the root, moves the last item to the root and moves it **down** to restore the heap.
- Items are ordered by distance, and by vertex number when distances are equal.

Dijkstra's algorithm runs from vertex `1` and calculates the shortest distance to all seven vertices. Outdated heap entries are skipped when they are extracted. The program then reconstructs the shortest path to the destination vertex `4` using a predecessor array.

The program also prints the heap contents after each of the first five successful heap operations.

### 5. Topological Sorting and Cycle Detection

A six-course prerequisite graph is stored as a directed graph. **Kahn's algorithm** repeatedly removes vertices that have no remaining prerequisites, using an in-degree array and a manual array queue.

| Prerequisite | Leads to |
|---|---|
| Programming Fundamentals | Object-Oriented Programming, Data Structures |
| Object-Oriented Programming | Data Structures, Database Systems |
| Data Structures | Algorithms |
| Algorithms | Software Engineering |
| Database Systems | Software Engineering |

If fewer vertices are processed than the number of courses, the graph contains a cycle and no valid ordering exists. The cycle demonstration adds the reverse edge `Data Structures → Programming Fundamentals` to create a cycle.

### 6. Personalized Parameters

Displays `RR`, `T` and `U`, the hash table size and hash formula, the BST key formula and keys, and the graph start and destination vertices.

## Main Menu

When the program starts, it displays the university banner with the student details and the computer's current system date and time (`DD-MM-YYYY hh:mm:ss AM/PM`), followed by the main menu:

1. Hash Table and Collision Handling
2. Binary Search Tree
3. Graph – Adjacency List, BFS and DFS
4. Dijkstra – Binary Min-Heap
5. Topological Sorting and Cycle Detection
6. Show Personalized Parameters
7. Exit Application

## Road Distance Data – Important Note

The graph edge weights in `CityGraph` are **demonstration values**, not measured road distances. The program banner and the graph output both display a placeholder warning for this reason.

Before final submission, replace the twelve edge weights with verified driving distances from Google Maps, record the unit and the date they were measured, and then update the expected Dijkstra results in this README.

| Edge | Demonstration weight |
|---|---:|
| 0 – 1 | 4 |
| 0 – 2 | 3 |
| 0 – 3 | 5 |
| 1 – 2 | 2 |
| 1 – 4 | 8 |
| 2 – 3 | 2 |
| 2 – 4 | 6 |
| 3 – 4 | 4 |
| 3 – 5 | 9 |
| 4 – 5 | 5 |
| 4 – 6 | 7 |
| 5 – 6 | 3 |

## Time and Space Complexity

Let `n` be the number of stored items, `m` the hash table size, `h` the tree height, `V` the number of vertices and `E` the number of edges.

| Data structure / algorithm | Operation | Time complexity |
|---|---|---|
| Hash table – separate chaining | Insert, search, delete | O(1 + n/m) average, O(n) worst case |
| Hash table – linear probing | Search, insert, delete | O(1) average at low to moderate load, O(m) worst case |
| Hash tables | Display | O(m + n) |
| Binary search tree | Insert, search, delete | O(log n) average, O(n) worst case (skewed tree); O(h) in general |
| Binary search tree | Traversals, height, display | O(n) |
| Binary search tree | Minimum / maximum | O(h) |
| Graph (adjacency list) | BFS | O(V + E) |
| Graph (adjacency list) | DFS | O(V + E) |
| Binary min-heap | Insert | O(log n) |
| Binary min-heap | Extract-min | O(log n) |
| Dijkstra (adjacency list + min-heap) | Shortest paths from one source | O((V + E) log V) |
| Kahn's topological sort | Ordering and cycle detection | O(V + E) |

**Space:** the hash tables use O(m + n) space. The BST uses O(n) space for its nodes, plus O(h) for recursion. The adjacency list uses O(V + E) space. Dijkstra uses O(V + E) space for the graph, distances, predecessors and heap. Kahn's algorithm uses O(V) additional space for the in-degree array, queue and result.

In linear probing, searches stop only at an `EMPTY` slot, so many `DELETED` slots can lengthen probe sequences.

## Compilation and Execution

### Requirements

Install Visual Studio Code and ensure that MinGW g++ is installed and available in the system `PATH`.

Verify the compiler:

```bash
g++ --version
```

### Open the source folder

Open the `Source_Code` folder in Visual Studio Code, then open the integrated terminal.

### Compile

```bash
g++ -std=c++17 -Wall -Wextra -pedantic Assignment4.cpp -o Assignment4.exe
```

### Run in Windows PowerShell

```powershell
.\Assignment4.exe
```

### Run in Git Bash

```bash
./Assignment4.exe
```

If compilation reports that `g++` is not recognized, configure the MinGW `bin` directory in the Windows `PATH` and reopen the terminal.

## Suggested Test Cases and Expected Results

The graph results below use the current **demonstration weights**. Update them after replacing the weights with verified distances.

| Component | Test | Expected result |
|---|---|---|
| Hash table | Show hash calculations | Indices match the table in the Hash Table module section |
| Hash table | Display chaining table | Bucket 0 holds `Khanpur Dam -> Haripur Main Bazaar`; bucket 5 holds `Haripur Sports Complex -> Khalabat Township -> DHQ Hospital Haripur` |
| Hash table | Display linear probing table | `Khalabat Township` is at index 6, `Khanpur Dam` at index 1 and `Haripur Sports Complex` at index 8; 10 keys stored, load factor 0.714 |
| Hash table | Search `University of Haripur` | Found in both tables |
| Hash table | Search a name that was never inserted | Not found in both tables |
| Hash table | Delete `Tarbela Dam` | Deleted from both tables; linear probing shows index 12 as `DELETED` |
| Hash table | Insert a duplicate place | A duplicate-key warning is shown |
| BST | Inorder traversal | `8 21 34 43 47 56 60 69 82 95` |
| BST | Preorder traversal | `43 8 21 34 56 47 69 60 82 95` |
| BST | Postorder traversal | `34 21 8 47 60 95 82 69 56 43` |
| BST | Height, minimum, maximum | Height 4 edges, minimum 8, maximum 95 |
| BST | Search 47, then search 100 | 47 found, 100 not found |
| BST | Delete root key 43 | New root is 47; inorder becomes `8 21 34 47 56 60 69 82 95` |
| BST | Delete 43 a second time | A "not found" message is shown |
| Graph | BFS from vertex 1 | `1, 2, 4, 0, 3, 5, 6` (DHQ Hospital, Main Bazaar, Khalabat Township, University, Bus Stand, Khanpur Dam, Tarbela Dam) |
| Graph | DFS from vertex 1 | `1, 2, 3, 4, 5, 6, 0` |
| Dijkstra | Shortest distances from vertex 1 | Vertex 0: 4, vertex 1: 0, vertex 2: 2, vertex 3: 4, vertex 4: 8, vertex 5: 13, vertex 6: 15 |
| Dijkstra | Path to vertex 4 | `DHQ Hospital Haripur -> Khalabat Township`, total weight 8 |
| Dijkstra | First five heap operations | Insert (0, V1), extract-min (0, V1), insert (2, V2), insert (8, V4), insert (4, V0) |
| Topological sort | Original course graph | `Programming Fundamentals, Object-Oriented Programming, Data Structures, Database Systems, Algorithms, Software Engineering` |
| Topological sort | Add reverse edge | `[CYCLE DETECTED]`, 0 of 6 vertices processed |
| Menu | Enter letters or an out-of-range number | An error message is shown and the menu asks again |

With the demonstration weights, three paths from vertex 1 to vertex 4 have the same total weight of 8: the direct road, `1 → 2 → 4` and `1 → 2 → 3 → 4`. The algorithm reports the direct road because a path replaces the current one only when it is strictly shorter.

## Memory Management and Error Handling

- Hash-table chain nodes and BST nodes are allocated dynamically and released with `delete` when removed.
- The chaining hash table and the binary search tree free all remaining nodes in their destructors.
- Empty and missing cases are reported with messages, for example a key that is not found or an empty tree.
- Menu input that is non-numeric or outside the valid range is rejected with an error message, and the menu asks again.
- Linear probing reports when the table is full and rejects duplicate keys.
- The BST ignores duplicate keys, and the graph and course-graph `addEdge` functions ignore invalid or repeated edges.
- Dijkstra reports an unreachable destination and ignores outdated heap entries.
- Kahn's algorithm reports a cycle when it cannot process every vertex.

## Known Limitations

- The edge weights are demonstration values (see the Road Distance Data section).
- The cycle demonstration adds an edge that stays in the course graph until the user leaves the Topological Sorting menu and enters it again; running the normal sort afterwards will also report a cycle.
- Place-name search and deletion are case-sensitive and need the exact name.
- The hash table size is fixed at 14, so linear probing cannot hold more than 14 keys.
- Option 7 of the Hash Table menu prints the linear-probing load factor for the initial ten keys as a reference value, then displays the current linear-probing table, which shows the actual load factor.

## Repository Structure

```text
DSA-Assignment-4-F24-0943/
│
├── README.md
│
├── Source_Code/
│   └── Assignment4.cpp
│
├── Screenshots/
│   ├── Hash_Table/
│   ├── BST/
│   ├── Graph/
│   ├── Dijkstra/
│   └── Topological_Sort/
│
└── Report/
    └── Assignment4_Report.pdf
```

Add your genuine screenshots to the relevant folders. Keep the report PDF in the `Report` folder.

## Screenshots and Practical Evidence

Capture original, unedited screenshots of the actual program running on your computer. Follow the university's screenshot instructions, including showing the full computer screen, Windows taskbar, system date and time, source filename, editor, terminal, and relevant input/output.

Suggested screenshot evidence:

- Program banner and main menu
- Hash calculations, the separate chaining table and the linear probing table
- Hash search and deletion
- BST structure, the three traversals, height, minimum and maximum
- BST deletion of the root key `43`
- Graph locations, adjacency list, BFS and DFS
- Dijkstra heap operations, the distance table and the reconstructed path
- Topological sorting of the original graph and the cycle-detection demonstration
- Personalized parameters screen

Do not add fabricated screenshots or describe unexecuted output as verified evidence.

## GitHub Repository

**Suggested repository name:** `DSA-Assignment-4-F24-0943` (change it if your assignment specifies a different name)

**GitHub URL:** Add your actual repository URL after creating and publishing the repository.

`[Add GitHub repository URL here]`

## Academic Integrity and Verification Note

This repository documents the implementation and the tests that should be performed. Before submission, compile and run the source code using your own MinGW g++ environment, replace the demonstration road weights with verified distances, capture genuine screenshots, and ensure that the report and repository contain your final work.
