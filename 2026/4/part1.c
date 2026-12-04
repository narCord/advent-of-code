#include <stdio.h>
#include <string.h>
#include <stdlib.h>
//#include <stdbool.h>

static char barcode_colors[] = {'r', 'o', 'y', 'g', 'b', 'v'};

int check_barcode(char *bc, size_t bc_len){
    char diff = 'z';
    int  instruction_count = 0;

    for (size_t i = 0; i < bc_len - 1; i++){
        if (bc[i] != '?'){
            diff = bc[i];
        }
    }

    return instruction_count = 0;
}

int main()
{
    FILE   *fp = fopen("input.txt", "r");
    char   buf[32];
    int    instruction_count = 0;
    char   *barcode;
    size_t barcode_len = 0;

    while (fgets(buf, 32, fp)){
        barcode= strtok(buf, "\n");
        barcode_len = strlen(barcode);

        //printf("%zu\n", barcode_len);
        printf("%s\n", barcode);
    }

    printf("Total de instrucciones: %d\n", instruction_count);

    fclose(fp);
    return 0;
}
