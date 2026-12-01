#include <stdio.h>
#include <stdlib.h>

// El input esta en una variable porque estaba en el trabajo y no tengo forma
// de compilar codigo, asi que utilice un editor online
// Tambien esta borrado porque en la pagina dice que no compartamos nuestro input
static unsigned short input[] = {0};

#define INPUT_LEN (sizeof(input)/sizeof(input[0]))

int compare(const void *a, const void *b){
    unsigned short x = *(const unsigned short*)a;
    unsigned short y = *(const unsigned short*)b;
    if (x > y) return 1;
    if (x < y) return -1;
    return 0;
}

int main() {
    qsort(input, INPUT_LEN, sizeof(input[0]), compare);  

    unsigned short max1 = 0;
    int max1_counter = 99999;
    unsigned short max2 = 0;
    int max2_counter = 99999;
    unsigned short max3 = 0;
    int max3_counter = 99999;
    unsigned short max_candidate = input[0];
    int max_candidate_counter = 99999;
    
    for (size_t i = 0; i < INPUT_LEN; i++){
        if (i > 0 && max_candidate != input[i]){
            if (max_candidate_counter < max3_counter){
                if (max_candidate_counter < max2_counter){
                    if (max_candidate_counter < max1_counter){
                        max3 = max2;
                        max3_counter = max2_counter;
                        max2 = max1;
                        max2_counter = max1_counter;
                        max1 = max_candidate;
                        max1_counter = max_candidate_counter;
                        max_candidate_counter = 99999;
                    }else{
                        max3 = max2;
                        max3_counter = max2_counter; 
                        max2 = max_candidate;
                        max2_counter = max_candidate_counter;
                        max_candidate_counter = 99999;
                    }
                }else{
                    max3 = max_candidate;
                    max3_counter = max_candidate_counter;
                    max_candidate_counter = 99999;
                }
            }
            max_candidate_counter = 0;
        }
        max_candidate = input[i];
        max_candidate_counter++;
        
    }
    
    printf("%d\n", max1 * max2 * max3);
    
    return 0;
}
