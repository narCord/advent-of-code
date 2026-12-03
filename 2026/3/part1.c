#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int find_squares(size_t line_length, int line_count, const char grid[line_count][line_length], int pos_y, int pos_x){
    int squares = 0;
    for (int j = pos_x + 1; j < line_length; j++){
        if (grid[pos_y][j] == '#'){
            int dist = j - pos_x;
            if (pos_y + dist < line_count
                && pos_x + dist < line_length
                && grid[pos_y + dist][pos_x] == '#' 
                && grid[pos_y + dist][pos_x + dist] == '#') squares++;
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
    
    int squares = 0;
    for (int i = 0; i < line_count - 1; i++){
        for (int j = 0; j < line_length - 1; j++){
            if (grid[i][j] == '#') squares += find_squares(line_length, line_count, grid, i, j);
        }        
    }
    printf("%d\n", squares);

    return 0;
}
