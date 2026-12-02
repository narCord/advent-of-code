#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

static char max_travel_pattern[] = {'r', 'v', 'b', 'g', 'y', 'o'};

#define PATTERN_LEN 6

int compare(const void *a, const void *b){
    uintptr_t x = (uintptr_t)strchr(max_travel_pattern, *(const char*)a);
    uintptr_t y = (uintptr_t)strchr(max_travel_pattern, *(const char*)b);
    
    if (x > y) return 1;
    if (x < y) return -1;
    return 0;
}

int main() {
    FILE *fp = fopen("input.txt", "r");
    char program[960];
    char current = '\0';
    int total_travel = 0;

    fgets(program, 960, fp);
    program[959] = '\0';

    qsort(program, 959, sizeof(program[0]), compare);
    
    for (int i = 0; program[i]; i++){
        if (current == program[i]){
            total_travel += 6;
        } else {
            total_travel += 5;
            current = program[i];
        }
    }

    printf("Total travel: %d\n", total_travel);

    fclose(fp);

    return 0;
}
