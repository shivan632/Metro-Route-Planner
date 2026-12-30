# Network State Diagram

Lifecycle states of the in-memory `Graph` and persistence synchronization with `data/metro_network.txt`.

```text
                    +-------------------+
                    |   UNINITIALIZED   |
                    +-------------------+
                              │
                graph_create() + ht_create()
                              │
                              ▼
                    +-------------------+
                    |       EMPTY       |
                    +-------------------+
                              │
             file_load_network() succeeds
                              │
                              ▼
                    +-------------------+
         ┌─────────►|   CLEAN (Loaded)  |◄──────────────┐
         │          |   is_dirty=false  |               │
         │          +-------------------+               │
         │                    │                         │
   Option 8 / 9         Option 5, 6, or 7        Option 8 (Save)
   (Save OK)         (Add Station / Add Edge /   succeeds
         │            Close Connection)                 │
         │                    │                         │
         │                    ▼                         │
         │          +-------------------+               │
         └──────────| MODIFIED (Dirty)  |───────────────┘
                    |   is_dirty=true   |
                    +-------------------+
                              │
                  Option 0 (Exit, user declines save)
                  OR Option 9 (after save succeeds)
                              │
                              ▼
                    +-------------------+
                    |   FREED / EXITED  |
                    |  (0 bytes leaked) |
                    +-------------------+
```

## State Invariants
- **CLEAN (`is_dirty == false`)**: In-memory `Graph` and `HashTable` match the contents last read from or written to disk.
- **MODIFIED (`is_dirty == true`)**: At least one runtime mutation succeeded since startup or last save. Exiting via Option `0` prompts the user before discarding unsaved changes; exiting via Option `9` saves automatically.
- **Save Failure Recovery**: If `file_save_network()` encounters an I/O error while writing the `.tmp` file, the original `data/metro_network.txt` remains untouched and `is_dirty` stays `true`.
