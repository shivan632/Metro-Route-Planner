# Project Overview: Metro Route Planner Using Graphs and Priority Queues in C

## 1. Purpose
Build a menu-driven C console application that models a city metro transit network and assists users with route planning, network exploration, and runtime network management.

This project fulfills the **Data Structures Using C Lab** examination for **Online MCA (January 2027)**.

## 2. Core Capabilities
- **Startup Persistence**: Load stations, bidirectional connections, distances (km), and travel times (minutes) from `data/metro_network.txt`.
- **Graph Representation**: Model the metro network as an undirected weighted graph using dynamically allocated **adjacency lists** (linked lists) and a dynamically resizing station array.
- **Fast Station Lookup**: Index station names in a custom **hash table** using separate chaining (with case-insensitive lookup and dynamic rehashing).
- **Shortest Route by Distance**: Compute the minimum-distance route between any two stations using **Dijkstra's algorithm** backed by a custom **min-heap priority queue**.
- **Fewest-Stations Route**: Compute the path with the minimum number of hops/stops using **Breadth-First Search (BFS)** backed by a custom **queue**.
- **Path Reconstruction**: Print routes station-by-station in forward order (`Source -> ... -> Destination`) using a custom **stack**.
- **Network Reachability Check**: Verify whether every station in the network is reachable from a given starting station using **Depth-First Search (DFS)**.
- **Runtime Editing**: Allow the user to add new stations, add new connections, and close (remove) existing connections interactively.
- **Exit Persistence & Cleanup**: Safely persist updates back to `data/metro_network.txt` before exiting and free 100% of dynamically allocated heap memory.

## 3. Deliverables
1. **Source Code**: Modular `.c` and `.h` files inside `src/` plus `Makefile`.
2. **Input Data File**: `data/metro_network.txt` containing at least 15 stations (18 stations planned) and valid connections.
3. **Project Report (`docs/report.pdf`)**:
   - Title & Objective
   - Data Structures Used (with diagrams)
   - Algorithms with Time & Space Complexity
   - Complete Source Code
   - Output Screenshots
   - Conclusion
4. **Submission Logistics**:
   - Email submission with subject: `DS Lab Project – <Your Name> – <Enrolment No.>`
   - Google Form completion (quiz + viva slot selection) by **1 January 2027**.
   - Live individual online viva (code explanation + live execution).
