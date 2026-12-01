/*
 * La solucion mas inteligente seria guardar cada coordenada
 * en un struct tal que {int x; int y;}; y comprobar si ya 
 * paso por cada coordenada.
 */

#include <stdio.h>
#include <string.h>
#include "input.h"

#define N 4000

// static inicializa todo a 0
static int house_grid[N][N];

int main(){
    int houses = 1;
    // crashea si se inicia asi, porque el default stack limit es de 8MB
    // int house_grid[N][N] = {0};
    int x = N/2;
    int y = N/2;
    int rx = x;
    int ry = y;
    int rs_turn = 0;
    house_grid[x][y] = 1; 

    for (size_t i = 0; input[i]; i++){
        switch (input[i]) {
            case '^':
                if (rs_turn){
                    if (house_grid[rx][++ry] == 0){
                        house_grid[rx][ry] = 1;
                        houses++;
                    }
                    rs_turn = 0;
                } else {
                    if (house_grid[x][++y] == 0){
                        house_grid[x][y] = 1;
                        houses++;
                    }
                    rs_turn = 1;
                }
                break;
            case 'v':
                if (rs_turn){
                    if (house_grid[rx][--ry] == 0){
                        house_grid[rx][ry] = 1;
                        houses++;
                    }
                    rs_turn = 0;
                } else {
                    if (house_grid[x][--y] == 0){
                        house_grid[x][y] = 1;
                        houses++;
                    }
                    rs_turn = 1;
                }
                break;
            case '>':
                if (rs_turn){
                    if (house_grid[++rx][ry] == 0){
                        house_grid[rx][ry] = 1;
                        houses++;
                    }
                    rs_turn = 0;
                } else {
                    if (house_grid[++x][y] == 0){
                        house_grid[x][y] = 1;
                        houses++;
                    }
                    rs_turn = 1;
                }
                break;
            case '<':
                if (rs_turn){
                    if (house_grid[--rx][ry] == 0){
                        house_grid[rx][ry] = 1;
                        houses++;
                    }
                    rs_turn = 0;
                } else {
                    if (house_grid[--x][y] == 0){
                        house_grid[x][y] = 1;
                        houses++;
                    }
                    rs_turn = 1;
                }
                break;
            break;
        } 

    }

    printf("Delivered to %d houses\n", houses);

    return 0;
}
