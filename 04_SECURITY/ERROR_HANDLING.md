# Error Handling Specification

## Principles
- **Never crash on bad user input or missing runtime data.**
- **Fail fast and cleanly on unrecoverable startup/OOM errors** (printing a clear message to `stderr` and freeing already-allocated memory before exiting).
- **Return explicit status codes** (`bool` or `enum Status`) from every module function rather than calling `exit()` inside library modules.

## Error Matrix

| Category | Condition | Handling & User Message | Program State |
|----------|-----------|-------------------------|---------------|
| Startup File | File missing or unreadable | Print `"Error: Could not open '<path>': <strerror>"` to `stderr`; free graph/table; exit `EXIT_FAILURE`. | Clean exit |
| File Format | Malformed line at line `L` | Print `"Parse error in '<path>' at line L: <reason>"`; abort load, free partial graph/table, exit `EXIT_FAILURE`. | Clean exit |
| Allocation | `malloc`/`calloc`/`realloc` returns `NULL` | Return `false` / `NULL` from module; caller reports `"Error: Out of memory."` and either aborts operation safely (runtime) or exits cleanly (startup). | Consistent (no half-mutations) |
| Menu Input | Non-numeric or out-of-range choice | Print `"Invalid choice. Please enter a number from 0 to 9."` | Loop continues |
| EOF on `stdin` | User presses Ctrl+D / Ctrl+Z or piped input ends | Treat cleanly as Exit request (prompt or save/cleanup safely without infinite loop!). | Clean exit |
| Station Lookup | Unknown station name entered | Print `"Station '<name>' not found."` | Loop continues |
| Duplicate Station | Station name already exists (case-insensitive) | Print `"Station '<name>' already exists."` | Unchanged |
| Invalid Edge | Self-loop (`A == B`), duplicate edge, or `dist <= 0` / `time <= 0` | Print specific reason (e.g., `"Cannot connect a station to itself."`, `"Connection already exists."`, `"Distance must be positive."`). | Unchanged |
| Missing Edge | Close connection when no direct link exists | Print `"No direct connection exists between '<A>' and '<B>'."` | Unchanged |
| Unreachable Path | `src` and `dest` are in disconnected components | Print `"No route exists between '<A>' and '<B>'."` | Unchanged |
| Save Failure | Temp file open/write/rename fails | Print `"Error: Failed to save network to '<path>'. Original file preserved."`; keep `is_dirty = true` and stay in menu so user can retry. | Original file intact |
