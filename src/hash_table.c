#include "hash_table.h"

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define HT_DEFAULT_BUCKETS 31U
#define HT_MAX_LOAD_NUM    3U
#define HT_MAX_LOAD_DEN    4U

/* Case-insensitive djb2 hash so lookups work regardless of input casing. */
static size_t ht_hash(const char *str, size_t bucket_count) {
    unsigned long hash = 5381UL;
    for (const unsigned char *p = (const unsigned char *)str; *p != '\0'; p++) {
        unsigned char lc = (unsigned char)tolower(*p);
        hash = ((hash << 5) + hash) + lc;
    }
    return (size_t)(hash % bucket_count);
}

/* Allocates a lowercased copy of name (pure C11, avoids POSIX strdup). */
static char *ht_dup_lower(const char *str) {
    size_t len = strlen(str);
    char *copy = malloc(len + 1);
    if (!copy) {
        return NULL;
    }
    for (size_t i = 0; i < len; i++) {
        copy[i] = (char)tolower((unsigned char)str[i]);
    }
    copy[len] = '\0';
    return copy;
}

static bool ht_equals_nocase(const char *lower_key, const char *query) {
    size_t i = 0;
    while (lower_key[i] != '\0' && query[i] != '\0') {
        if (lower_key[i] != (char)tolower((unsigned char)query[i])) {
            return false;
        }
        i++;
    }
    return lower_key[i] == '\0' && query[i] == '\0';
}

static bool ht_rehash(HashTable *ht) {
    if (ht->bucket_count > (SIZE_MAX - 1) / 2) {
        return false;
    }
    size_t new_count = ht->bucket_count * 2 + 1;
    if (new_count > SIZE_MAX / sizeof(HashNode *)) {
        return false;
    }

    HashNode **new_buckets = calloc(new_count, sizeof(HashNode *));
    if (!new_buckets) {
        return false;
    }

    for (size_t i = 0; i < ht->bucket_count; i++) {
        HashNode *curr = ht->buckets[i];
        while (curr) {
            HashNode *next = curr->next;
            size_t idx = ht_hash(curr->key, new_count);
            curr->next = new_buckets[idx];
            new_buckets[idx] = curr;
            curr = next;
        }
    }

    free(ht->buckets);
    ht->buckets = new_buckets;
    ht->bucket_count = new_count;
    return true;
}

HashTable *ht_create(size_t initial_buckets) {
    size_t count = initial_buckets > 0 ? initial_buckets : HT_DEFAULT_BUCKETS;
    if (count > SIZE_MAX / sizeof(HashNode *)) {
        return NULL;
    }

    HashTable *ht = malloc(sizeof(HashTable));
    if (!ht) {
        return NULL;
    }

    ht->buckets = calloc(count, sizeof(HashNode *));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }

    ht->bucket_count = count;
    ht->size = 0;
    return ht;
}

bool ht_insert(HashTable *ht, const char *name, int station_id) {
    if (!ht || !name || name[0] == '\0' || station_id < 0) {
        return false;
    }

    if (ht_find(ht, name) != -1) {
        return false;
    }

    if ((ht->size + 1) * HT_MAX_LOAD_DEN > ht->bucket_count * HT_MAX_LOAD_NUM) {
        /* If rehash fails under memory pressure, continue inserting into existing buckets. */
        (void)ht_rehash(ht);
    }

    char *lower_key = ht_dup_lower(name);
    if (!lower_key) {
        return false;
    }

    HashNode *node = malloc(sizeof(HashNode));
    if (!node) {
        free(lower_key);
        return false;
    }

    size_t idx = ht_hash(lower_key, ht->bucket_count);
    node->key = lower_key;
    node->station_id = station_id;
    node->next = ht->buckets[idx];
    ht->buckets[idx] = node;
    ht->size++;
    return true;
}

int ht_find(const HashTable *ht, const char *name) {
    if (!ht || !name || name[0] == '\0') {
        return -1;
    }

    size_t idx = ht_hash(name, ht->bucket_count);
    const HashNode *curr = ht->buckets[idx];
    while (curr) {
        if (ht_equals_nocase(curr->key, name)) {
            return curr->station_id;
        }
        curr = curr->next;
    }
    return -1;
}

bool ht_contains(const HashTable *ht, const char *name) {
    return ht_find(ht, name) != -1;
}

size_t ht_size(const HashTable *ht) {
    return ht ? ht->size : 0;
}

void ht_destroy(HashTable *ht) {
    if (!ht) {
        return;
    }

    for (size_t i = 0; i < ht->bucket_count; i++) {
        HashNode *curr = ht->buckets[i];
        while (curr) {
            HashNode *next = curr->next;
            free(curr->key);
            free(curr);
            curr = next;
        }
    }
    free(ht->buckets);
    free(ht);
}
