#include <stdio.h>

static int pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};

#define PATTERN_LEN 6

int main() {
    FILE *fp = fopen("input.txt", "r");
    int c = 0;
    int travel = 0;
    int total_travel = 0;
    int pattern_pos = 0;

    while ((c = fgetc(fp)) != EOF){
        if (c == pattern[pattern_pos]){
            total_travel += 6;
        }else{
            while (c != pattern[pattern_pos]){
                pattern_pos++;
                travel++;
                if (pattern_pos == PATTERN_LEN) pattern_pos = 0;
            }
            total_travel += travel;
            travel = 0;
        }
    }

    printf("Total travel: %d\n", total_travel);

    fclose(fp);
    return 0;
}
