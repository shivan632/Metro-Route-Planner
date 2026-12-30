# Main Application Flow

## 1. Startup -> Menu Loop -> Exit

```text
[Program Start]
      │
      ▼
Initialize Graph (graph_create) & HashTable (ht_create)
      │
      ▼
Load "data/metro_network.txt" (file_load_network)
      │
      ├──► [Load Failed / Allocation Error] ──► Print error, cleanup, exit(EXIT_FAILURE)
      │
      ▼ (Load OK: is_dirty = false)
Display Welcome Banner & Network Summary (Stations, Connections)
      │
      ▼
┌───────────────────────────────────────────────────────────┐
│                      MENU LOOP                            │
│  1. Display Metro Network (Stations & Connections)        │
│  2. Find Shortest Route by Distance (Dijkstra)            │
│  3. Find Route with Fewest Stations (BFS)                 │
│  4. Check Network Reachability from a Station (DFS)       │
│  5. Add New Station                                       │
│  6. Add New Connection                                    │
│  7. Close (Remove) Connection                             │
│  8. Save Network Now                                      │
│  9. Save & Exit                                           │
│  0. Exit Without Saving (if dirty, prompt confirmation)   │
└───────────────────────────────────────────────────────────┘
      │
      ├── Option 1..8 ──► Validate Input ──► Execute Handler ──► Loop
      │
      ├── Option 9 ──► file_save_network() ──► [Cleanup] ──► exit(EXIT_SUCCESS)
      │
      └── Option 0 / EOF ──► If is_dirty, ask "Save before exit? (y/n)"
                              ├── 'y' ──► file_save_network() ──► [Cleanup]
                              └── 'n' ──► [Cleanup]
                                                │
                                                ▼
                                     ht_destroy(ht)
                                     graph_destroy(g)
                                     exit(EXIT_SUCCESS)
```

## 2. Startup Path Resolution
- Accepts optional CLI argument `argv[1]` as custom data file path; defaults to `"data/metro_network.txt"`.
- Tracks `bool is_dirty` in `main.c`: set to `true` whenever a station is added, a connection is added, or a connection is closed; reset to `false` on successful `file_save_network()`.
