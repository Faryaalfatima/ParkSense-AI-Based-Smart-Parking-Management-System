# ParkSense: AI-Based Smart Parking Management System

ParkSense is a C++ console application that manages parking slots and reservations, allocates free slots, prioritizes incoming requests, and suggests the nearest free slot. It was built as the **Data Structures Lab semester project** and uses five core data structures, each one chosen for a specific job in the system.

---

## Features

- **Slot management:** add, delete and display parking slots, always sorted by slot ID
- **Priority requests:** Emergency, VIP and Normal requests are served in that order, and earlier requests win ties
- **Automatic allocation:** the next most urgent request is given the first free slot
- **Waiting list:** requests that find no free slot wait in line (first in, first out)
- **Fast lookup:** find, cancel or check out a reservation by number plate
- **Nearby suggestion:** find the closest free slot using shortest-path search on the parking map
- **Checkout:** frees the slot and automatically serves the next car in the waiting list

---

## Data Structures Used

| Data Structure | Implementation | Role in ParkSense |
|---|---|---|
| **Binary Search Tree** | Array-based, child links stored as indexes | Stores all parking slots sorted by slot ID (insert, search, delete, sorted display, first free slot) |
| **Min Heap** | Array-based | Priority queue of pending requests, the most urgent request is always at the root |
| **Queue** | Circular array | Waiting list when no slot is free (FIFO) |
| **Hash Table** | Separate chaining | Finds a reservation (plate to slot ID) in constant time on average |
| **Graph** | Adjacency matrix, Dijkstra's algorithm | Models the parking lot map and finds the nearest free slot from a starting point |

---

## How It Works

```
New request
    |
    v
Min Heap (ordered by priority: Emergency, VIP, Normal)
    |
    v
Most urgent request is taken out
    |
    v
BST: find a free slot
    |
    +-- Slot found  --> slot is marked occupied, reservation saved in the Hash Table
    |
    +-- No slot     --> request joins the Queue (waiting list)

Checkout
    |
    v
Hash Table finds the plate --> BST frees the slot --> next car in the Queue gets it

Nearby suggestion
    |
    v
Graph (Dijkstra) finds the closest free slot, using the BST to check which slots are free
```

---

## Project Structure

```
ParkSense/
├── ParkSense/
│   ├── main.cpp         # Menu and program flow
│   ├── Slot.h           # Shared classes: Slot, Request, Reservation, constants
│   ├── BST.h            # Binary Search Tree of parking slots
│   ├── MinHeap.h        # Min Heap of priority requests
│   ├── Queue.h          # Circular queue (waiting list)
│   ├── HashTable.h      # Hash Table with chaining (plate to slot ID)
│   ├── Graph.h          # Parking map and nearest free slot (Dijkstra)
│   └── ParkSense.sln    # Visual Studio solution
├── Frontend/
│   └── parksense-preview.html   # Visual walk-through of the project
└── README.md
```

---

## Getting Started

### Requirements

- Visual Studio (with the C++ desktop development workload), or any C++11 compiler such as g++

### Run with Visual Studio

1. Clone the repository
2. Open `ParkSense/ParkSense.sln`
3. Press **Ctrl + F5** to build and run

### Run with g++

```bash
cd ParkSense
g++ -std=c++11 main.cpp -o parksense
./parksense
```

### Notes

- Use slot IDs from **1 to 50**. The graph supports node IDs from 0 to 50, where node 0 can be used as the entrance.
- Enter number plates **without spaces** (for example `LEA-1234`).

---

## Frontend Preview

The `Frontend` folder contains `parksense-preview.html`, a visual walk-through of the project. Open it in any browser to see cars entering a parking lot, requests being prioritized, bays being filled, and the nearby search in action. It is a visual demo, and the core logic lives in the C++ code above.

---

## What We Learned

- How to choose the right data structure for each part of a real problem instead of using one structure for everything
- How a BST, a heap, a queue, a hash table and a graph work together inside a single program
- How to implement these structures without ready-made library containers, which made their inner workings much clearer
- How to plan, divide and integrate work in a team using Git and GitHub
- How to use AI as a planning and brainstorming partner while still writing and understanding our own core logic

---

## Team

| Name | GitHub | Contribution |
|---|---|---|
| **Faryal Fatima** | [@faryalfatima6](https://github.com/faryalfatima6) | Project setup, shared classes, BST, Min Heap, Queue, base menu, poster |
| **Rameen** | [@rameenajmal](https://github.com/rameenajmal) | Hash Table, Graph, search, cancel, checkout and nearby features, frontend preview, demo video |

**Course:** Data Structures Lab, Semester Project
**University:** FAST University
