#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_INVALID 1000000

typedef struct {
    uint64_t lo;
    uint64_t hi;
} Range;

static uint64_t invalid_ids[MAX_INVALID];
static size_t invalid_count = 0;

/* Compare for qsort */
int cmp_u64(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a;
    uint64_t y = *(const uint64_t *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

/* Count decimal digits */
int digits(uint64_t n) {
    int d = 0;
    do {
        d++;
        n /= 10;
    } while (n);
    return d;
}

/* Build repeated number */
uint64_t repeat(uint64_t base, int base_len, int reps) {
    uint64_t result = 0;
    uint64_t pow10 = 1;
    for (int i = 0; i < base_len; i++) pow10 *= 10;

    for (int i = 0; i < reps; i++) {
        result = result * pow10 + base;
    }
    return result;
}

/* Generate all invalid IDs up to max_id */
void generate_invalid(uint64_t max_id) {
    int max_len = digits(max_id);

    for (int L = 1; L <= max_len; L++) {
        for (int k = 1; k <= L / 2; k++) {
            if (L % k != 0) continue;

            int reps = L / k;
            uint64_t start = 1;
            for (int i = 1; i < k; i++) start *= 10;
            uint64_t end = start * 10 - 1;

            for (uint64_t base = start; base <= end; base++) {
                uint64_t val = repeat(base, k, reps);
                if (val > max_id) break;
                if (invalid_count < MAX_INVALID) {
                    invalid_ids[invalid_count++] = val;
                }
            }
        }
    }

    qsort(invalid_ids, invalid_count, sizeof(uint64_t), cmp_u64);

    /* Deduplicate */
    size_t w = 0;
    for (size_t i = 0; i < invalid_count; i++) {
        if (i == 0 || invalid_ids[i] != invalid_ids[i - 1]) {
            invalid_ids[w++] = invalid_ids[i];
        }
    }
    invalid_count = w;
}

int main(void) {
    char *line = NULL;
    size_t cap = 0;

    if (getline(&line, &cap, stdin) <= 0) {
        return 1;
    }

    Range ranges[1024];
    size_t range_count = 0;
    uint64_t max_id = 0;

    char *tok = strtok(line, ",");
    while (tok) {
        uint64_t lo, hi;
        if (sscanf(tok, "%lu-%lu", &lo, &hi) == 2) {
            ranges[range_count++] = (Range){ lo, hi };
            if (hi > max_id) max_id = hi;
        }
        tok = strtok(NULL, ",");
    }

    generate_invalid(max_id);

    uint64_t sum = 0;
    for (size_t i = 0; i < invalid_count; i++) {
        uint64_t v = invalid_ids[i];
        for (size_t r = 0; r < range_count; r++) {
            if (v >= ranges[r].lo && v <= ranges[r].hi) {
                sum += v;
                break;
            }
        }
    }

    printf("%lu\n", sum);

    free(line);
    return 0;
}

