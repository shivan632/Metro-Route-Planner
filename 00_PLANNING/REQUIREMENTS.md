# Requirements Checklist

Every requirement from the Lab Work Examination brief mapped to trackable checkboxes.

## Functional Requirements
- [x] **Menu-Driven CLI**: Interactive console menu for all user operations.
- [x] **Startup File Load**: Load stations, connections, and distance/travel time from `data/metro_network.txt` at startup.
- [x] **Weighted Graph (Adjacency List)**: Store the metro network as a weighted graph using linked-list adjacency lists.
- [x] **Hash Table with Chaining**: Store station names in a hash table with separate chaining for fast name-to-ID lookup.
- [x] **Shortest Route by Distance (Dijkstra + Min-Heap)**: Find the shortest distance path between two stations using Dijkstra's algorithm and a custom min-heap priority queue.
- [x] **Fewest-Stations Route (BFS + Queue)**: Find the route with the fewest stops between two stations using BFS and a custom queue.
- [x] **Path Reconstruction (Stack)**: Reconstruct and print the complete route station-by-station using a custom stack.
- [x] **Reachability Check (DFS)**: Check whether every station is reachable from a user-selected station using DFS (and report unreachable stations if any).
- [x] **Add Station at Runtime**: Allow adding a new station (rejecting duplicates/invalid names).
- [x] **Add Connection at Runtime**: Allow adding a connection with positive distance and travel time between two existing stations.
- [x] **Close (Remove) Connection at Runtime**: Allow closing/removing an existing connection between two stations.
- [x] **Save on Exit**: Save the updated network back to `data/metro_network.txt` before exiting (and optionally offer explicit save).
- [x] **Zero Memory Leaks**: Free all dynamically allocated memory before the program terminates.

## Implementation Rules
- [x] **Self-Implemented Data Structures Only**:
  - [x] Linked list (adjacency list & chaining & stack/queue nodes)
  - [x] Hash table (with chaining)
  - [x] Min-heap priority queue
  - [x] Queue
  - [x] Stack
- [x] **No External Libraries**: Use only standard C headers (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `limits.h`, `errno.h`, `float.h`).
- [x] **Dynamic Memory Allocation**: Use `malloc`/`calloc`/`realloc`/`free`; do NOT hardcode a fixed maximum number of stations.
- [x] **Minimum Network Size**: Test thoroughly with at least **15 stations** (target: 18 stations).

## Submission & Examination Requirements
- [x] Source code (`.c` and `.h` files) and `data/metro_network.txt` ready.
- [x] Project report (`docs/report.pdf`) includes:
  - [x] Title
  - [x] Objective
  - [x] Data Structures Used (with diagrams)
  - [x] Algorithms with Time Complexity
  - [x] Source Code
  - [x] Output Screenshots
  - [x] Conclusion
- [ ] Email sent with subject: `DS Lab Project – <Your Name> – <Enrolment No.>` before **1 January 2027**.
- [ ] Google Form submitted (`https://forms.gle/1TWaAyhn4ahzWNgF7`) before **1 January 2027**.
- [ ] Prepared for live online viva (walkthrough + live demo).
