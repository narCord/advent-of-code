#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*
typedef struct coords {
    int x;
    int y;
} coords;

static coords light_grid[1000][1000];
*/

typedef struct{
    int x1;
    int y1;
    int x2;
    int y2;
 } Coords;

static int light_grid[1000][1000];

// accedo a cada elemento tal que instruction[i];
static char *instruction[] = {"turn on", "turn off", "toggle"};

unsigned long long check_lit(){
    unsigned long long lit = 0;

    for (int i = 0; i < 1000; i++)
        for (int j = 0; j < 1000; j++)
            lit += light_grid[i][j];

    return lit;
}

int parse_instruction(char *s){
    //turn on
    if (strncmp(s, instruction[0], 7) == 0) return 1;
    //turn off
    if (strncmp(s, instruction[1], 8) == 0) return 2;
    //toggle
    if (strncmp(s, instruction[2], 6) == 0) return 3;

    return 0;
}

Coords parse_coords(char *s){
    Coords c;
    int first_pair = 1;
    int x, y, read;

    while(*s){
        if (sscanf(s, "%d,%d%n", &x, &y, &read) == 2){
            if (first_pair){
                c.x1 = x; 
                c.y1 = y; 
                first_pair = 0;
            } else {
                c.x2 = x;
                c.y2 = y;
            }
            s += read;
        } else{
            s++;
        }
    }   

    return c;
}

void turn_on(Coords c){
    for (int i = c.x1; i < c.x2 + 1; i++)
        for (int j = c.y1; j < c.y2 + 1; j++)
            light_grid[i][j] += 1;
}

void turn_off(Coords c){
    for (int i = c.x1; i < c.x2 + 1; i++)
        for (int j = c.y1; j < c.y2 + 1; j++)
            if (light_grid[i][j] > 0) light_grid[i][j] -= 1;
}

void toggle(Coords c){
    for (int i = c.x1; i < c.x2 + 1; i++)
        for (int j = c.y1; j < c.y2 + 1; j++){
            light_grid[i][j] += 2;
            /*
            if (light_grid[i][j])
                light_grid[i][j] = 0;
            else
                light_grid[i][j] = 1;
            */
        }
}

int main(){
    FILE *fp = fopen("input.txt", "r");
    char line[64];
    struct instruction; 

    while(fgets(line, 64, fp)){
        Coords c = parse_coords(line);
        int i = parse_instruction(line);
        if (i == 1) turn_on(c);
        if (i == 2) turn_off(c);
        if (i == 3) toggle(c);
    }
    
    printf("Lit: %llu\n", check_lit());

    return 0;
}
