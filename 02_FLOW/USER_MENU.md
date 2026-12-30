# User Menu Specification

## Menu Display
```text
==================================================
   METRO ROUTE PLANNER (Stations: 18 | Tracks: 23)
==================================================
1. Display Metro Network
2. Shortest Route by Distance (Dijkstra)
3. Route with Fewest Stations (BFS)
4. Check Network Reachability (DFS)
5. Add New Station
6. Add New Connection
7. Close (Remove) Connection
8. Save Network
9. Save and Exit
0. Exit
--------------------------------------------------
Enter choice:
```

## Option Behaviors

| Choice | Action | Inputs Prompted | Expected Output |
|--------|--------|-----------------|-----------------|
| `1` | Display Metro Network | None | Lists every station `[ID] Name` and its adjacent connections `(Neighbor, X.XX km, Y min)`. |
| `2` | Shortest Route (Dijkstra) | Source name, Destination name | If `src == dest`: distance `0.00 km`, 0 stops. If reachable: `A -> B -> C`, total stops, total distance (km), total travel time (min). Else: `"No route exists between A and B."` |
| `3` | Fewest Stations (BFS) | Source name, Destination name | Path with minimum stops (`A -> ... -> B`), number of hops/stations, and cumulative distance/time. |
| `4` | Reachability Check (DFS) | Starting station name | `"All N stations are reachable from <Start>."` OR `"M of N stations reachable. Unreachable: <list>"`. |
| `5` | Add New Station | Station name | Confirms `[ID] <Name> added.` Rejects blank names, names containing `|`, or duplicate names (case-insensitive). |
| `6` | Add New Connection | Station A, Station B, Distance (km), Travel Time (min) | Adds bidirectional track. Rejects unknown stations, self-loops, non-positive numbers, or existing connections. |
| `7` | Close Connection | Station A, Station B | Removes bidirectional track between A and B. Reports error if either station doesn't exist or no direct connection exists. |
| `8` | Save Network | None | Writes to `data/metro_network.txt` safely, clears dirty flag, prints `"Network saved successfully."` |
| `9` | Save and Exit | None | Saves network, frees all memory, exits cleanly with code `0`. |
| `0` | Exit | Optional `Save changes? (y/n)` if unsaved edits exist | Saves if `'y'`, skips if `'n'`, frees all memory, exits with code `0`. |
| Invalid | Out-of-range / non-numeric | — | Prints `"Invalid choice. Please enter a number from 0 to 9."` and re-displays prompt. |
