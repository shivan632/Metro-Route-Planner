# Data File Format (`data/metro_network.txt`)

## 1. Design Rationale
Station names frequently contain spaces (e.g., `Rajiv Chowk`, `Hauz Khas`). Using a pipe delimiter (`|`) allows clean, unambiguous line parsing with `fgets` without requiring quote-escaping.

## 2. Grammar (EBNF-style)
```text
file        := { blank_or_comment } stations_hdr { station_line | blank_or_comment } connections_hdr { conn_line | blank_or_comment }
blank_or_comment := [ whitespace ] ( '\n' | '#' any_chars '\n' )
stations_hdr := "STATIONS" whitespace uint '\n'
station_line := "S|" station_name '\n'
connections_hdr := "CONNECTIONS" whitespace uint '\n'
conn_line    := "C|" station_name "|" station_name "|" pos_double "|" pos_int '\n'
station_name := non-empty string without '|', '\r', '\n' (trimmed of leading/trailing spaces)
pos_double   := floating-point value > 0.0 (distance in km)
pos_int      := integer > 0 (travel time in minutes)
```

## 3. Canonical Example
```text
# Metro Network Data File
STATIONS 4
S|Rajiv Chowk
S|New Delhi
S|Kashmere Gate
S|Mandi House
CONNECTIONS 3
C|Rajiv Chowk|New Delhi|1.6|3
C|New Delhi|Kashmere Gate|3.8|7
C|Rajiv Chowk|Mandi House|1.9|4
```

## 4. Parsing Rules
1. Lines starting with `#` (after trimming leading whitespace) or blank lines are ignored.
2. `STATIONS <N>` declares the expected station count (`N >= 0`), used only for validation/logging—actual storage grows dynamically and does **not** depend on a fixed cap.
3. Each `S|<name>` registers a station in the `Graph` and `HashTable`. Duplicate names (case-insensitive) fail validation or are rejected cleanly.
4. `CONNECTIONS <M>` precedes connection records.
5. Each `C|<src>|<dst>|<dist_km>|<time_min>` looks up `<src>` and `<dst>` in the `HashTable`, validates `<src> != <dst>`, `dist_km > 0`, `time_min > 0`, and adds an undirected edge (`src <-> dst`).
6. On save, the program writes:
   - Header comments
   - `STATIONS <graph->count>` and all `S|<name>` in ID order `0 .. count - 1`
   - `CONNECTIONS <unique_edge_count>` and each edge once where `u < edge->dest_id` as `C|<name_u>|<name_v>|<dist:.2f>|<time>`
