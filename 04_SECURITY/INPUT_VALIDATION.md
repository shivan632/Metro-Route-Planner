# Input Validation Rules

Applies to both interactive `stdin` prompts and `data/metro_network.txt` parsing.

## 1. General String Input Rules
- **Never use `scanf("%s", ...)` or `gets()`**: Always read lines with bounded `fgets(buf, sizeof(buf), stream)`.
- **Long Line Detection**: Check whether `'\n'` was found in `buf`. If missing and not at `EOF`, flush the rest of the line from the stream and reject the input as too long rather than splitting one entry across two prompts.
- **Trimming**: Strip leading and trailing whitespace (`' '`, `'\t'`, `'\r'`, `'\n'`).

## 2. Station Name Validation
- Must be non-empty after trimming (`strlen > 0`).
- Must not contain the field delimiter `'|'` or non-printable control characters (`iscntrl((unsigned char)c)`).
- Must be unique case-insensitively (`ht_find(ht, name) == -1` before adding).

## 3. Numeric Input Validation
- **Menu Choice / Travel Time (`int`)**:
  - Parse using `strtol(str, &endptr, 10)` with `errno = 0`.
  - Reject if `endptr == str` (no digits), `*endptr != '\0'` (trailing garbage like `"2abc"`), `errno == ERANGE`, or out of domain range (`0..9` for menu; `> 0` and `<= INT_MAX` for `travel_time_min`).
- **Distance (`double`)**:
  - Parse using `strtod(str, &endptr)` with `errno = 0`.
  - Reject if `endptr == str`, `*endptr != '\0'`, `errno == ERANGE`, `!(dist > 0.0)` (rejects `0`, negatives, `NaN`), or `!isfinite(dist)` (or check against reasonable upper bound / `DBL_MAX`).

## 4. Connection Rules
- Source and destination must both resolve to valid `station_id`s in the `HashTable`.
- Self-loops forbidden: `src_id != dest_id`.
- Duplicate edges forbidden on add: `!graph_has_connection(g, src_id, dest_id)`.
- Non-existent edges rejected cleanly on close/remove.

## 5. File Parsing Validation (`data/metro_network.txt`)
- Track line number `line_no` for clear diagnostic messages (`"Error at line 14: ..."`).
- Require `STATIONS <N>` header before `S|...` entries, and `CONNECTIONS <M>` before `C|...` entries.
- Verify exact field count on `S|...` (2 tokens) and `C|...` (5 tokens).
- Reject lines referencing unknown station names or malformed numbers instead of silently inserting corrupt edges.
