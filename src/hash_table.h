#ifndef METRO_HASH_TABLE_H
#define METRO_HASH_TABLE_H

#include <stdbool.h>
#include <stddef.h>

/* Chained bucket node mapping a lowercased station name to its integer station ID. */
typedef struct HashNode {
    char *key;
    int station_id;
    struct HashNode *next;
} HashNode;

/* Hash table using separate chaining and dynamic rehashing. */
typedef struct HashTable {
    HashNode **buckets;
    size_t bucket_count;
    size_t size;
} HashTable;

/* Creates a hash table with initial_buckets (defaults if 0). Returns NULL on OOM. */
HashTable *ht_create(size_t initial_buckets);

/* Inserts a station name -> station_id mapping (case-insensitive).
 * Returns false if name is invalid, already exists, or memory allocation fails. */
bool ht_insert(HashTable *ht, const char *name, int station_id);

/* Looks up station_id by name (case-insensitive). Returns -1 if not found. */
int ht_find(const HashTable *ht, const char *name);

/* Returns true if name exists in the hash table (case-insensitive). */
bool ht_contains(const HashTable *ht, const char *name);

/* Returns the number of unique station entries stored in the table. */
size_t ht_size(const HashTable *ht);

/* Frees all keys, chain nodes, bucket array, and HashTable struct (NULL-safe). */
void ht_destroy(HashTable *ht);

#endif /* METRO_HASH_TABLE_H */
