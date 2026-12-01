#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

void find_largest_index(char *, long long*, int, int*, int);

int main(){
  FILE *fp;
  char *bank = NULL;
  char **end_ptr = NULL;
  size_t n = 0;
  ssize_t nread;
  int length = 0;
  int index = 0;
  int max_pos = 12;
  long long joltage = 0;
  unsigned long long total_joltage = 0;
  long bank_joltage = 0;

  fp = fopen("input", "r");

  while(nread = (getline(&bank, &n, fp)) != -1){
    length = strlen(bank) - 1;
    for (int i = 1; i <= 12; i++){
      //printf("%s", bank);
      find_largest_index(bank, &joltage, length, &index, max_pos);
      max_pos--;
      //printf("\n\n");
    }
    //printf("%lld\n", joltage);
    index = 0;
    max_pos = 12;

    //printf("bnk: %s", bank);
    //printf("jltg: %d\n", bank_joltage);
    total_joltage += joltage;
    joltage = 0;
  }

  printf("%llu\n", total_joltage);

  fclose(fp);
  return 0;
}

void find_largest_index(char *bank, long long *joltage, int len, int *starting_index, int max_pos){
  int largest = -1;

  for (int i = *starting_index; i <= len - max_pos; i++){
    if ((bank[i] - '0') > largest){
      largest = bank[i] - '0';
      *starting_index = i+1;
    }
  }
  
  *joltage = (*joltage * 10) + largest; 

  //printf("largest %d , max_pos %d, starting_index, %d", largest, max_pos, *starting_index);
}
