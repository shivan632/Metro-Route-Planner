#include "file_io.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum ParseSection {
    SEC_EXPECT_STATIONS = 0,
    SEC_IN_STATIONS,
    SEC_IN_CONNECTIONS
} ParseSection;

/* Reads an arbitrarily long line from fp (without trailing '\n').
 * Sets *out_eof = true at EOF with no chars read; *out_oom = true on OOM. */
static char *read_dynamic_line(FILE *fp, bool *out_eof, bool *out_oom) {
    *out_eof = false;
    *out_oom = false;

    size_t cap = 128;
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf) {
        *out_oom = true;
        return NULL;
    }

    int ch = 0;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\r') {
            continue;
        }
        if (ch == '\n') {
            break;
        }
        if (len + 1 >= cap) {
            if (cap > SIZE_MAX / 2) {
                free(buf);
                *out_oom = true;
                return NULL;
            }
            size_t new_cap = cap * 2;
            char *tmp = realloc(buf, new_cap);
            if (!tmp) {
                free(buf);
                *out_oom = true;
                return NULL;
            }
            buf = tmp;
            cap = new_cap;
        }
        buf[len++] = (char)ch;
    }

    if (ch == EOF && len == 0) {
        free(buf);
        *out_eof = true;
        return NULL;
    }

    buf[len] = '\0';
    return buf;
}

static char *trim_whitespace(char *str) {
    while (*str != '\0' && isspace((unsigned char)*str)) {
        str++;
    }
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
    return str;
}

static bool has_control_chars(const char *str) {
    for (const unsigned char *p = (const unsigned char *)str; *p != '\0'; p++) {
        if (iscntrl(*p)) {
            return true;
        }
    }
    return false;
}

static bool parse_nonneg_ulong(const char *str, unsigned long *out_val) {
    if (!str || *str == '\0' || *str == '-') {
        return false;
    }
    errno = 0;
    char *endptr = NULL;
    unsigned long val = strtoul(str, &endptr, 10);
    if (errno == ERANGE || endptr == str) {
        return false;
    }
    while (*endptr != '\0') {
        if (!isspace((unsigned char)*endptr)) {
            return false;
        }
        endptr++;
    }
    *out_val = val;
    return true;
}

static bool parse_pos_int(const char *str, int *out_val) {
    if (!str || *str == '\0') {
        return false;
    }
    errno = 0;
    char *endptr = NULL;
    long val = strtol(str, &endptr, 10);
    if (errno == ERANGE || endptr == str || *endptr != '\0') {
        return false;
    }
    if (val <= 0 || val > INT_MAX) {
        return false;
    }
    *out_val = (int)val;
    return true;
}

static bool parse_pos_double(const char *str, double *out_val) {
    if (!str || *str == '\0') {
        return false;
    }
    errno = 0;
    char *endptr = NULL;
    double val = strtod(str, &endptr);
    if (errno == ERANGE || endptr == str || *endptr != '\0') {
        return false;
    }
    if (!(val > 0.0) || !isfinite(val)) {
        return false;
    }
    *out_val = val;
    return true;
}

/* Splits line on '|' into up to max_fields pointers in-place. */
static size_t split_pipe_fields(char *line, char *fields[], size_t max_fields) {
    size_t count = 0;
    char *curr = line;

    while (count < max_fields) {
        fields[count++] = curr;
        char *sep = strchr(curr, '|');
        if (!sep) {
            break;
        }
        *sep = '\0';
        curr = sep + 1;
    }
    return count;
}

static bool starts_with_keyword(const char *line, const char *kw) {
    size_t len = strlen(kw);
    return strncmp(line, kw, len) == 0 && isspace((unsigned char)line[len]);
}

bool file_load_network(const char *path, Graph *graph, HashTable *ht) {
    if (!path || !graph || !ht) {
        return false;
    }

    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "Error: Could not open '%s': %s\n", path, strerror(errno));
        return false;
    }

    ParseSection section = SEC_EXPECT_STATIONS;
    unsigned long expected_stations = 0;
    unsigned long expected_connections = 0;
    unsigned long loaded_stations = 0;
    unsigned long loaded_connections = 0;
    unsigned long line_no = 0;
    bool ok = true;

    while (ok) {
        bool eof = false;
        bool oom = false;
        char *raw = read_dynamic_line(fp, &eof, &oom);
        if (oom) {
            fprintf(stderr, "Error: Out of memory reading '%s'.\n", path);
            ok = false;
            break;
        }
        if (eof) {
            break;
        }

        line_no++;
        char *line = trim_whitespace(raw);

        if (line[0] == '\0' || line[0] == '#') {
            free(raw);
            continue;
        }

        if (section == SEC_EXPECT_STATIONS) {
            if (!starts_with_keyword(line, "STATIONS") ||
                !parse_nonneg_ulong(trim_whitespace(line + 8), &expected_stations)) {
                fprintf(stderr, "Parse error in '%s' at line %lu: expected 'STATIONS <count>'.\n",
                        path, line_no);
                ok = false;
            } else {
                section = SEC_IN_STATIONS;
            }
        } else if (section == SEC_IN_STATIONS) {
            if (starts_with_keyword(line, "CONNECTIONS")) {
                if (!parse_nonneg_ulong(trim_whitespace(line + 11), &expected_connections)) {
                    fprintf(stderr,
                            "Parse error in '%s' at line %lu: invalid CONNECTIONS count.\n",
                            path, line_no);
                    ok = false;
                } else if (loaded_stations != expected_stations) {
                    fprintf(stderr,
                            "Parse error in '%s' at line %lu: expected %lu stations, found %lu.\n",
                            path, line_no, expected_stations, loaded_stations);
                    ok = false;
                } else {
                    section = SEC_IN_CONNECTIONS;
                }
            } else if (strncmp(line, "S|", 2) == 0) {
                char *fields[3];
                size_t nfields = split_pipe_fields(line, fields, 3);
                if (nfields != 2) {
                    fprintf(stderr,
                            "Parse error in '%s' at line %lu: invalid station record.\n",
                            path, line_no);
                    ok = false;
                } else {
                    char *name = trim_whitespace(fields[1]);
                    if (name[0] == '\0' || has_control_chars(name)) {
                        fprintf(stderr,
                                "Parse error in '%s' at line %lu: invalid station name.\n",
                                path, line_no);
                        ok = false;
                    } else if (ht_contains(ht, name)) {
                        fprintf(stderr,
                                "Parse error in '%s' at line %lu: duplicate station '%s'.\n",
                                path, line_no, name);
                        ok = false;
                    } else {
                        int id = graph_add_station(graph, name);
                        if (id < 0 || !ht_insert(ht, name, id)) {
                            fprintf(stderr,
                                    "Error in '%s' at line %lu: failed to register station '%s'.\n",
                                    path, line_no, name);
                            ok = false;
                        } else {
                            loaded_stations++;
                        }
                    }
                }
            } else {
                fprintf(stderr,
                        "Parse error in '%s' at line %lu: expected 'S|<name>' or 'CONNECTIONS <count>'.\n",
                        path, line_no);
                ok = false;
            }
        } else { /* SEC_IN_CONNECTIONS */
            if (strncmp(line, "C|", 2) == 0) {
                char *fields[6];
                size_t nfields = split_pipe_fields(line, fields, 6);
                if (nfields != 5) {
                    fprintf(stderr,
                            "Parse error in '%s' at line %lu: expected 5 fields in connection.\n",
                            path, line_no);
                    ok = false;
                } else {
                    char *src_name = trim_whitespace(fields[1]);
                    char *dst_name = trim_whitespace(fields[2]);
                    char *dist_str = trim_whitespace(fields[3]);
                    char *time_str = trim_whitespace(fields[4]);

                    int u = graph_lookup_station(graph, ht, src_name);
                    int v = graph_lookup_station(graph, ht, dst_name);
                    double dist = 0.0;
                    int travel_time = 0;

                    if (u < 0 || v < 0) {
                        fprintf(stderr,
                                "Parse error in '%s' at line %lu: unknown station in connection.\n",
                                path, line_no);
                        ok = false;
                    } else if (!parse_pos_double(dist_str, &dist) ||
                               !parse_pos_int(time_str, &travel_time)) {
                        fprintf(stderr,
                                "Parse error in '%s' at line %lu: invalid distance or time.\n",
                                path, line_no);
                        ok = false;
                    } else if (!graph_add_connection(graph, u, v, dist, travel_time)) {
                        fprintf(stderr,
                                "Parse error in '%s' at line %lu: invalid or duplicate connection.\n",
                                path, line_no);
                        ok = false;
                    } else {
                        loaded_connections++;
                    }
                }
            } else {
                fprintf(stderr,
                        "Parse error in '%s' at line %lu: expected 'C|<src>|<dst>|<dist>|<time>'.\n",
                        path, line_no);
                ok = false;
            }
        }

        free(raw);
    }

    if (fclose(fp) != 0) {
        fprintf(stderr, "Warning: Error closing '%s': %s\n", path, strerror(errno));
    }

    if (ok) {
        if (section == SEC_EXPECT_STATIONS) {
            fprintf(stderr, "Parse error in '%s': missing STATIONS section.\n", path);
            return false;
        }
        if (section == SEC_IN_STATIONS) {
            fprintf(stderr, "Parse error in '%s': missing CONNECTIONS section.\n", path);
            return false;
        }
        if (loaded_connections != expected_connections) {
            fprintf(stderr, "Parse error in '%s': expected %lu connections, found %lu.\n",
                    path, expected_connections, loaded_connections);
            return false;
        }
    }

    return ok;
}

static char *make_suffixed_path(const char *path, const char *suffix) {
    size_t len = strlen(path) + strlen(suffix);
    char *out = malloc(len + 1);
    if (!out) {
        return NULL;
    }
    memcpy(out, path, strlen(path));
    memcpy(out + strlen(path), suffix, strlen(suffix) + 1);
    return out;
}

static bool write_network_stream(FILE *fp, const Graph *graph) {
    if (fprintf(fp, "# Metro Network Data File\n") < 0 ||
        fprintf(fp, "# Format:\n") < 0 ||
        fprintf(fp, "# STATIONS <count>\n") < 0 ||
        fprintf(fp, "# S|<station_name>\n") < 0 ||
        fprintf(fp, "# CONNECTIONS <count>\n") < 0 ||
        fprintf(fp, "# C|<station_a>|<station_b>|<distance_km>|<travel_time_min>\n\n") < 0) {
        return false;
    }

    if (fprintf(fp, "STATIONS %lu\n", (unsigned long)graph->count) < 0) {
        return false;
    }
    for (size_t i = 0; i < graph->count; i++) {
        if (fprintf(fp, "S|%s\n", graph->stations[i].name) < 0) {
            return false;
        }
    }

    if (fprintf(fp, "\nCONNECTIONS %lu\n", (unsigned long)graph->edge_count) < 0) {
        return false;
    }
    for (size_t i = 0; i < graph->count; i++) {
        int u = graph->stations[i].id;
        const AdjNode *curr = graph->stations[i].head;
        while (curr) {
            if (u < curr->dest_id) {
                if (fprintf(fp, "C|%s|%s|%.2f|%d\n",
                            graph->stations[u].name,
                            graph->stations[curr->dest_id].name,
                            curr->distance_km,
                            curr->travel_time_min) < 0) {
                    return false;
                }
            }
            curr = curr->next;
        }
    }

    return !ferror(fp);
}

bool file_save_network(const char *path, const Graph *graph) {
    if (!path || !graph) {
        return false;
    }

    char *tmp_path = make_suffixed_path(path, ".tmp");
    char *bak_path = make_suffixed_path(path, ".bak");
    if (!tmp_path || !bak_path) {
        free(tmp_path);
        free(bak_path);
        return false;
    }

    FILE *fp = fopen(tmp_path, "w");
    if (!fp) {
        fprintf(stderr, "Error: Could not create temporary file '%s': %s\n",
                tmp_path, strerror(errno));
        free(tmp_path);
        free(bak_path);
        return false;
    }

    bool write_ok = write_network_stream(fp, graph);
    if (fflush(fp) != 0) {
        write_ok = false;
    }
    if (fclose(fp) != 0) {
        write_ok = false;
    }

    if (!write_ok) {
        fprintf(stderr, "Error: Failed writing network data to '%s'.\n", tmp_path);
        (void)remove(tmp_path);
        free(tmp_path);
        free(bak_path);
        return false;
    }

    /* Try direct atomic rename first (succeeds on POSIX and when target doesn't exist). */
    if (rename(tmp_path, path) == 0) {
        free(tmp_path);
        free(bak_path);
        return true;
    }

    /* On Windows, rename fails if target exists: swap via temporary backup so target is never lost. */
    (void)remove(bak_path);
    if (rename(path, bak_path) != 0) {
        fprintf(stderr, "Error: Could not replace '%s': %s\n", path, strerror(errno));
        (void)remove(tmp_path);
        free(tmp_path);
        free(bak_path);
        return false;
    }

    if (rename(tmp_path, path) != 0) {
        fprintf(stderr, "Error: Could not finalize save to '%s': %s\n", path, strerror(errno));
        (void)rename(bak_path, path);
        (void)remove(tmp_path);
        free(tmp_path);
        free(bak_path);
        return false;
    }

    (void)remove(bak_path);
    free(tmp_path);
    free(bak_path);
    return true;
}
