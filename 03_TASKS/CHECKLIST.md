# Submission & Viva Checklist

## 1. Code & Data Package
- [x] All `.c` and `.h` files present in `src/`
- [x] `Makefile` compiles cleanly with `-std=c11 -Wall -Wextra -pedantic` (zero warnings)
- [x] `data/metro_network.txt` contains >= 15 stations (18 stations included)
- [x] All 5 custom data structures (Graph/AdjList, HashTable, Min-Heap, Queue, Stack) implemented without external libraries
- [x] No hardcoded station limits (`malloc`/`realloc`/`free` used cleanly)
- [x] Memory leak verification passed (0 leaks across 1,769 tracked allocations)

## 2. Project Report (`docs/report.pdf`)
- [x] Title page (`Metro Route Planner Using Graphs and Priority Queues in C`, Shivan Mishra, `112610170009` / `PRVENO-001546555`, July 2026 / Semester 1)
- [x] Objective
- [x] Data Structures Used (with diagrams for Graph/Adjacency List, Hash Table, Min-Heap, Queue, Stack)
- [x] Algorithms with Time & Space Complexity (Dijkstra, BFS, Stack Path Reconstruction, DFS, djb2 Hashing)
- [x] Complete Source Code (cleanly formatted)
- [x] Output Screenshots (Menu, Network Display, Dijkstra vs BFS comparison, DFS Reachability, Add/Close/Save)
- [x] Conclusion

## 3. Email & Form Submission (Deadline: 1 January 2027)
- [x] Fill in your Name and Enrolment No. on the report title page
- [ ] Email attachments: all `.c`/`.h` files, `data/metro_network.txt`, and `docs/report.pdf`
- [ ] Email subject line: `DS Lab Project – Shivan Mishra – 112610170009`
- [ ] Google Form completed: `https://forms.gle/1TWaAyhn4ahzWNgF7` (project quiz + viva slot)

## 4. Live Viva Preparation
- [ ] Can explain why adjacency list + hash table IDs avoid dangling pointers on `realloc`
- [ ] Can explain Dijkstra lazy-deletion in Min-Heap vs `decrease_key`
- [ ] Can trace BFS vs Dijkstra difference on `Central Secretariat -> Lajpat Nagar`
- [ ] Can explain how Stack reverses `parent[]` array for forward printing
- [ ] Ready to compile and run live on screen
