# Test Plan (18-Station Metro Network)

Baseline dataset: `data/metro_network.txt` (18 stations, 23 bidirectional connections).

## Test Cases

| ID | Feature | Test Scenario & Input | Expected Result |
|----|---------|-----------------------|-----------------|
| TC01 | Startup Load | Launch `./metro_planner` with `data/metro_network.txt` | Loads 18 stations and 23 connections with zero errors. |
| TC02 | Display Network | Menu Option `1` | Prints all 18 stations (`0`–`17`) and symmetric neighbor lists with distance (km) & time (min). |
| TC03 | Case-Insensitive Hash Lookup | Option `2`, Source: `rajiv chowk`, Dest: `HAUZ KHAS` | Resolves both stations via HashTable and prints route with original capitalization. |
| TC04 | Dijkstra vs BFS Difference | Option `2` (`Central Secretariat` -> `Lajpat Nagar`) vs Option `3` (`Central Secretariat` -> `Lajpat Nagar`) | **Dijkstra**: `Central Secretariat -> INA -> Lajpat Nagar` (`3.90 km`, 2 hops). **BFS**: `Central Secretariat -> Lajpat Nagar` (`6.20 km`, 1 hop). |
| TC05 | Same Source & Destination | Option `2` (`New Delhi` -> `New Delhi`) | Prints `New Delhi`, `0 stops`, `0.00 km`, `0 min`. |
| TC06 | Full Reachability (DFS) | Option `4`, Start: `Kashmere Gate` | Reports `All 18 stations are reachable from Kashmere Gate.` |
| TC07 | Close Connection & Disconnected DFS | Option `7` close `Botanical Garden` <-> `Noida Sector 18`, then Option `4` from `Kashmere Gate` | Connection removed; DFS reports `17 of 18 stations reachable` and lists `Noida Sector 18` as unreachable. |
| TC08 | Unreachable Route | After TC07, Option `2` and Option `3` from `Rajiv Chowk` to `Noida Sector 18` | Both report `No route exists between Rajiv Chowk and Noida Sector 18.` cleanly without crash. |
| TC09 | Add Station & Dynamic Growth | Option `5`: add `Vaishali`, then add `20` more stations in a test script | Station added; dynamic array & hash table resize past initial capacity without error. |
| TC10 | Add Connection & Reroute | Option `6`: connect `Noida Sector 18` <-> `Vaishali` (`3.4 km`, `6 min`) and `Yamuna Bank` <-> `Vaishali` (`5.0 km`, `9 min`), then Option `4` | All stations become reachable again; Dijkstra finds route through `Vaishali`. |
| TC11 | Input Validation | Enter unknown station `"Atlantis"`, negative distance `-2.5`, duplicate station `"Rajiv Chowk"`, invalid menu `"abc"` | Every invalid input is rejected with clear error message; program stays responsive. |
| TC12 | Persistence Round-Trip | Option `9` (Save & Exit), then relaunch program and run Option `1` | Newly added stations/connections and closed connections persist accurately in `data/metro_network.txt`. |
| TC13 | Dirty Exit Prompt | Make an edit (Option `5`), select Option `0`, answer `n` | Exits cleanly without overwriting `data/metro_network.txt`. |
| TC14 | Memory Leak Check | Run TC01–TC12 under Valgrind / ASan (`-fsanitize=address`) | `0 bytes in 0 blocks` definitely/indirectly lost; 0 invalid memory accesses. |
