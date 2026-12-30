# Agent Instructions

Mandatory rules when generating, modifying, or reviewing C code for this project:

1. **Zero External Libraries**:
   - Use ONLY ISO C11 standard library headers (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`, `stdbool.h`, `stdint.h`, `limits.h`, `float.h`, `errno.h`, `math.h`).
   - Do NOT include POSIX-only headers (`unistd.h`, `strings.h`) or non-standard functions (`strdup`, `strcasecmp`, `getline`, `getch`, `conio.h`).
2. **Self-Implement All 5 Data Structures**:
   - Weighted Graph with Adjacency List (linked lists)
   - Hash Table with Separate Chaining
   - Min-Heap Priority Queue
   - Linked-List Queue
   - Linked-List Stack
3. **No Fixed Station Caps**:
   - Never declare fixed-size arrays like `Station stations[100];` or `#define MAX_STATIONS 50`.
   - Always allocate and grow station storage, hash table buckets, and min-heap arrays dynamically with `malloc` / `calloc` / `realloc` / `free`.
4. **Follow Project Specs**:
   - Adhere strictly to `01_LOGIC/DATA_FILE_FORMAT.md`, `01_LOGIC/MEMORY_MODEL.md`, `04_SECURITY/INPUT_VALIDATION.md`, `04_SECURITY/SAFE_MEMORY.md`, and `05_AGENT_CONTEXT/CONVENTIONS.md`.
5. **Zero Compiler Warnings**:
   - Every file must compile cleanly under `gcc -std=c11 -Wall -Wextra -pedantic -Werror`.
6. **Verify Before Declaring Done**:
   - Compile, run tests against the 18-station dataset (`data/metro_network.txt`), and verify memory cleanup before finalizing.
