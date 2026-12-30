# Safe Memory Management Rules

## 1. Core Allocation Discipline
1. **Check Every Allocation**: Every `malloc`, `calloc`, and `realloc` return value MUST be checked for `NULL`.
2. **Safe `realloc` Pattern**: Never overwrite the original pointer directly with `realloc`:
   ```c
   Station *tmp = realloc(g->stations, new_cap * sizeof(Station));
   if (!tmp) {
       return false; /* original g->stations remains valid and freeable */
   }
   g->stations = tmp;
   ```
3. **Integer Overflow Guard**: Before multiplying `new_cap * sizeof(T)`, verify `new_cap <= SIZE_MAX / sizeof(T)`.
4. **Zero-Initialize Structs**: Initialize newly grown array slots or newly allocated structs explicitly (`head = NULL`, `name = NULL`) so cleanup never frees uninitialized pointers.

## 2. Anti-Leak & Anti-Double-Free Rules
1. **NULL After Free**: Whenever a pointer inside a persistent structure is freed (e.g., removing an `AdjNode` or resizing buckets), immediately unlink or set to `NULL`.
2. **Single-Owner Cleanup**: Each function that allocates temporary arrays (`dist`, `parent`, `visited`) frees all of them through a single `cleanup:` label or unified exit path—even when an allocation fails halfway through!
3. **Symmetric Edge Rollback**: In `graph_add_connection(u, v, ...)`:
   - Allocate `node_uv` and `node_vu` **both** before linking either into the lists. If either `malloc` returns `NULL`, free the other and return `false` so the graph never ends up half-connected.
4. **NULL-Safe Destroyers**: Every `*_destroy(T *obj)` checks `if (!obj) return;` at entry.
5. **No `strdup` Dependency**: Implement `str_dup_safe(const char *s)` using `strlen` + `malloc` + `memcpy` to stay strictly ISO C11 compliant.

## 3. Verification Gates
- Compile and test with `-fsanitize=address,undefined` (when supported by compiler) or Valgrind `--leak-check=full --show-leak-kinds=all`.
- Test OOM/error exit paths (e.g., missing/corrupt input file) to confirm cleanup runs without leaks.
