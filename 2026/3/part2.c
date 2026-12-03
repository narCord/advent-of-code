#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Vector Vector;

struct Vector{
    int x;
    int y;
};

int find_non_aligned_squares(size_t line_length, int line_count, const char grid[line_count][line_length], Vector pos){
    Vector v1;
    Vector v2;
    int squares = 0;
    for (int i = pos.y + 1; i < line_count; i++){
        for (int j = pos.x + 1; j < line_length; j++){
            if (grid[i][j] == '#'){
                v1.x = j - pos.x;
                v1.y = i - pos.y;
                v2.x = v1.y;
                v2.y = -v1.x;
            
                if (pos.x + v2.x < line_length
                    && pos.y + v2.y < line_count
                    && pos.x + (v1.x + v2.x) < line_length
                    && pos.y + (v1.y + v2.y) < line_count 
                    && grid[pos.y + v2.y][pos.x + v2.x] == '#'
                    && grid[pos.y + (v1.y + v2.y)][pos.x + (v1.x + v2.x)] == '#') squares++;
            }
        }
    }
    return squares;
}

int find_aligned_squares(size_t line_length, int line_count, const char grid[line_count][line_length], Vector pos){
    int squares = 0;
    for (int j = pos.x + 1; j < line_length; j++){
        if (grid[pos.y][j] == '#'){
            int dist = j - pos.x;
            if (pos.y + dist < line_count
                && pos.x + dist < line_length
                && grid[pos.y + dist][pos.x] == '#' 
                && grid[pos.y + dist][pos.x + dist] == '#') squares++;
        }
    }
    return squares;
}

int main(){
    FILE *fp = fopen("input.txt", "r");
    char buf[256];
    size_t line_length = 0;
    int line_count = 0;
    char *line;
    
    while (fgets(buf, 256, fp)){
        line = strtok(buf, "\n");
        line_length = strlen(line);
        line_count++;
    }

    fclose(fp);

    printf("Line length: %zu\n", line_length);
    printf("Line count: %d\n", line_count);

    char grid[line_count][line_length];

    int row = 0;
    fp = fopen("input.txt", "r");
    while(fgets(buf, 256, fp)){
        line = strtok(buf, "\n");
        for (size_t i = 0; i < line_length; i++)
            grid[row][i] = line[i];
        row++;
    }
    fclose(fp);
    
    Vector pos;
    int squares = 0;
    for (int i = 0; i < line_count - 1; i++){
        for (int j = 0; j < line_length - 1; j++){
            if (grid[i][j] == '#'){
                pos.x = j;
                pos.y = i;
                squares += find_aligned_squares(line_length, line_count, grid, pos);
                squares += find_non_aligned_squares(line_length, line_count, grid, pos);
            }
        }        
    }
    printf("%d\n", squares);

    return 0;
}
