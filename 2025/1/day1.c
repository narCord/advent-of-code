#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int dial = 50;
int pass = 0;

void rotate_left(int value, int *p){
    for (int i = 0; i < value; i++){
        dial == 0 ? dial = 99 : dial-- ;
	if (dial == 0) (*p)++;
    }
}

void rotate_right(int value, int *p){
    for (int i = 0; i < value; i++){
        dial == 99 ? dial = 0 : dial++ ;
	if (dial == 0) (*p)++;
    }
}

int main(){
    FILE *fp;
    char instruction[6];
    char *rot_value_ptr = &instruction[0];
    int rot_value = 0;
    int pass = 0;
    int *pass_ptr = &pass;
    
    fp = fopen("input.txt", "r");
    while (fgets(instruction, 6, fp)){
        rot_value = (int) atoi(rot_value_ptr+1);
        printf("%s", instruction);
        switch (instruction[0]) {
            case 'R':
                rotate_right(rot_value, pass_ptr);
                printf("Count = %d, ", rot_value); 
                printf("Dial = %d, ", dial); 
                break;
            case 'L':
                rotate_left(rot_value, pass_ptr);
                printf("Count = %d, ", rot_value); 
                printf("Dial = %d, ", dial); 
                break;
        }
        printf("\n---------------------\n");
        //if (dial == 0) pass++;
    }
    printf("Password %d\n", pass);

    return 0;
}
