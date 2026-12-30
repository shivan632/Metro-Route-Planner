# File Safety Specification

## 1. Safe Startup Loading
- Open `data/metro_network.txt` in read mode (`"r"`).
- Check `fopen(...) != NULL` before reading.
- Validate every record before committing or fail cleanly with complete cleanup if corrupt.
- Close the `FILE *` handle on every return path (success and error).

## 2. Atomic-Style Safe Save
Never truncate `data/metro_network.txt` directly with `fopen(path, "w")` before confirming all data can be written! If disk is full or `fprintf` fails mid-way, the existing data file would be destroyed.

**Save Sequence**:
1. Construct temporary path `<path>.tmp` (e.g., `data/metro_network.txt.tmp`).
2. Open `<path>.tmp` in `"w"` mode. If `NULL`, report error and return `false`.
3. Write header, all `STATIONS`, and all `CONNECTIONS` (canonical order: `u < v`).
4. Check `ferror(fp)` and the return value of `fflush(fp)` and `fclose(fp)`.
   - If any write/flush/close fails: `remove(tmp_path)` and return `false`. Original file remains untouched.
5. Replace the target file:
   - On Windows (`rename` fails if destination exists in C standard on some implementations) vs POSIX:
     - First try `rename(tmp_path, path)`.
     - If `rename` fails and target exists (common on Windows MSVCRT): back up `path` -> `<path>.bak` (`remove(bak)` first if needed, `rename(path, bak)`), then `rename(tmp_path, path)`. On success, `remove(bak)`. If second rename fails, restore `rename(bak, path)`!
   - This guarantees **zero data loss** on both Windows and Linux/macOS!
