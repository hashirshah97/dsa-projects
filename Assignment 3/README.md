# DSA Assignment 3 – Food Delivery Order Management System

## Student Information

| Field | Details |
|---|---|
| Student Name | Syed Hashir Shah |
| University | University of Haripur |
| Department | Information Technology |
| Subject | Data Structures and Algorithms |
| Assignment | Assignment 3 |
| Roll Number | F24-0943 |
| Section | A |
| Programming Language | C++17 |

## Project Overview

The **Food Delivery Order Management System** is a menu-driven C++ console application developed to demonstrate the practical implementation of fundamental data structures and searching/sorting algorithms.

The system manages food delivery orders and demonstrates how different data structures can be used for normal order processing, priority-based serving, double-ended operations, and record searching.

The project implements the required data structures manually using linked lists, pointers, arrays, and dynamically allocated nodes. It does not use STL containers such as `queue`, `list`, `deque`, `vector`, `map`, or `priority_queue`, and it does not use built-in sorting or searching algorithms for the required operations.

## Project Objectives

- Implement a queue using a singly linked list and demonstrate FIFO processing.
- Implement a priority queue using a sorted singly linked list.
- Preserve FIFO order among orders having equal priority.
- Implement a deque using a doubly linked list.
- Implement linear search on the original order array.
- Sort a copy of the array using manual Bubble Sort.
- Implement binary search on the sorted array.
- Count and display comparisons during searching.
- Handle empty data structures and invalid menu input.
- Demonstrate dynamic memory management through linked-list nodes.

## Personalized Parameters

The project uses the personalized values specified for roll number `F24-0943`.

| Parameter | Value |
|---|---:|
| RR | 43 |
| T | 4 |
| U | 3 |
| Number of original records | 11 |
| Original order IDs | 4301–4311 |
| VIP order ID | 4399 |
| Existing search ID | 4311 |
| Missing search ID | 4300 |

### Number of Records

`N = 8 + (RR mod 5)`

`N = 8 + (43 mod 5) = 8 + 3 = 11`

### Priority Formula

`Priority(k) = ((k × (U + 2) + T) mod 3) + 1`

For this assignment:

`Priority(k) = ((k × 5 + 4) mod 3) + 1`

Priority meanings:

- `1` – Highest
- `2` – Medium
- `3` – Normal

The 11 original records use the order IDs `4301` through `4311`. The additional VIP order has ID `4399` and priority `1`.

The VIP order is assigned arrival sequence `12`. The priority queue places orders in ascending priority-number order and preserves arrival order among equal priorities. Therefore, the VIP order does not move ahead of earlier orders that also have priority `1`.

## Technologies and Requirements

- **Language:** C++
- **IDE:** Visual Studio Code
- **Compiler:** MinGW g++
- **Interface:** Console-based menu system

### Standard headers used

- `<iostream>` – Console input and output
- `<iomanip>` – Formatted output
- `<string>` – Order IDs and text fields
- `<ctime>` – System date and time for the program banner
- `<limits>` – Input-buffer handling

No external libraries are required.

## Implemented Data Structures

### 1. Queue – Singly Linked List

The queue stores orders in their arrival order and follows **FIFO (First In, First Out)**.

Each node contains an `Order` record and a pointer to the next node. The queue maintains front and rear pointers.

Implemented operations:

- `enqueue()` – Adds an order at the rear.
- `dequeue()` – Removes the order at the front.
- `front()` – Retrieves the front order.
- `rear()` – Retrieves the rear order.
- `isEmpty()` – Checks whether the queue is empty.
- `display()` – Displays all queued orders.

The required demonstration inserts all 11 original orders, removes the first three orders individually, displays the front, rear and size after each removal, and tests an empty queue.

### 2. Priority Queue – Sorted Singly Linked List

The priority queue stores orders in ascending priority-number order. A smaller priority number represents a higher priority.

Implemented operations:

- `insert()` – Inserts an order in its correct priority position.
- `serveNext()` – Removes and serves the highest-priority order.
- `display()` – Displays the priority queue.
- `serveAll()` – Serves all remaining orders.
- `isEmpty()` – Checks whether the priority queue is empty.

**Stable priority ordering:** When priorities are equal, a new order is inserted after existing orders with that priority. This preserves FIFO order among equal-priority orders.

The required demonstration inserts all 11 original orders one by one, displays the queue after every insertion, inserts VIP order `4399`, and serves all orders individually.

### 3. Deque – Doubly Linked List

A deque (double-ended queue) allows insertion and deletion at both the front and rear.

Each node contains an order record and two pointers: `previous` and `next`. The deque maintains front and rear pointers.

Implemented operations:

- `insertFront()` – Inserts an order at the front.
- `insertRear()` – Inserts an order at the rear.
- `deleteFront()` – Removes an order from the front.
- `deleteRear()` – Removes an order from the rear.
- `display()` – Displays deque contents.
- `isEmpty()` – Checks whether the deque is empty.

The required demonstration inserts all 11 original orders at the rear, inserts VIP order `4399` at the front, removes original order `4311` from the rear, demonstrates deletion from the front, and tests empty-deque handling.

## Implemented Algorithms

### 4. Linear Search

Linear search checks the original array sequentially, starting at index `0`, until the target ID is found or all records have been checked.

Required test cases:

- `4311` – Expected: Found.
- `4300` – Expected: Not found.

The program displays the comparisons and total comparison count for each search.

### 5. Bubble Sort and Binary Search

Binary search requires sorted data. The program first copies the 11 original records into a separate array and sorts that copy in ascending order of order ID using a manually implemented Bubble Sort.

It then performs binary search on the sorted copy.

Required test cases:

- `4311` – Expected: Found.
- `4300` – Expected: Not found.

During each binary-search iteration, the program displays the `low`, `mid`, and `high` indices and their corresponding order IDs, along with the comparison count.

The original record array remains unchanged.

## Main Menu

When the program starts, it displays the student identification banner with the computer's current system date and time, followed by the main menu:

1. Queue Operations
2. Priority Queue Operations
3. Deque Operations
4. Linear Search
5. Binary Search
6. Display Personalized Records
7. Exit

Each data-structure section provides its own submenu and required demonstration.

## Time and Space Complexity

Let `n` represent the number of elements in the relevant data structure or array.

| Data structure / algorithm | Operation | Time complexity |
|---|---|---|
| Queue (singly linked list) | Enqueue | O(1) |
| Queue (singly linked list) | Dequeue | O(1) |
| Queue (singly linked list) | Front / Rear | O(1) |
| Queue (singly linked list) | Display | O(n) |
| Priority queue (sorted linked list) | Insert | O(n) worst case |
| Priority queue (sorted linked list) | Serve next | O(1) |
| Priority queue (sorted linked list) | Display | O(n) |
| Deque (doubly linked list) | Insert at either end | O(1) |
| Deque (doubly linked list) | Delete at either end | O(1) |
| Deque (doubly linked list) | Display | O(n) |
| Linear search | Search | O(1) best, O(n) worst |
| Bubble Sort | Sort | O(n) best with early-exit check, O(n²) average and worst |
| Binary search | Search sorted array | O(1) best, O(log n) worst |

The linked-list structures use **O(n)** space for their nodes. The searching algorithms use **O(1)** auxiliary space, excluding the input array. The binary-search demonstration also creates a separate array copy of 11 records, which uses **O(n)** additional storage. Bubble Sort is implemented in-place on that copy and uses **O(1)** additional working space.


## Suggested Test Cases

| Component | Test | Expected result |
|---|---|---|
| Queue | Enqueue 11 original records | All 11 records appear in arrival order |
| Queue | Dequeue three times | Orders 4301, 4302 and 4303 are removed |
| Queue | Dequeue an empty queue | An empty-queue message is displayed |
| Priority Queue | Insert original orders and VIP | Orders are sorted by priority, with FIFO for ties |
| Priority Queue | Serve all orders | All 12 orders are served in priority/FIFO order |
| Deque | Insert 11 orders at rear | Original arrival order is displayed |
| Deque | Insert VIP at front | Order 4399 appears at the front |
| Deque | Delete from rear | Order 4311 is removed |
| Deque | Delete from front | The current front order is removed |
| Linear Search | Search for 4311 | Record is found |
| Linear Search | Search for 4300 | Record is not found |
| Binary Search | Search for 4311 | Record is found in sorted array |
| Binary Search | Search for 4300 | Record is not found in sorted array |

## Memory Management and Error Handling

- Linked-list nodes are allocated dynamically when inserted.
- Removed nodes are released using `delete`.
- Queue, priority queue, and deque destructors call their respective `clear()` functions to release remaining nodes.
- Empty queue, priority queue, and deque operations are handled with messages rather than dereferencing null pointers.
- The menu input function handles non-numeric input and clears the input stream before asking again.
- The deque updates both `previous` and `next` links when inserting or deleting nodes at either end.
