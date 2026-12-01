#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int find_joltage(char *, int);

int main(){
  FILE *fp;
  char *bank = NULL;
  char **end_ptr = NULL;
  size_t n = 0;
  ssize_t nread;
  int length;
  int total_joltage = 0;
  int bank_joltage = 0;

  fp = fopen("input", "r");

  while(nread = (getline(&bank, &n, fp)) != -1){
    length = strlen(bank);
    bank_joltage = find_joltage(bank, length);
    //printf("bnk: %s", bank);
    //printf("jltg: %d\n", bank_joltage);
    total_joltage += bank_joltage;
  }

  printf("%d\n", total_joltage);

  fclose(fp);
  return 0;
}

int find_joltage(char *bank, int len){
  int joltage;
  int ten = -1, unit = -1;
  
  for (int i = 0; i < len; i++){
    if ((bank[i] - '0') > unit){
      unit = bank[i] - '0';
      //printf("char: %c\n", bank[i]);
      //printf("unit: %d\n", unit);
      if (unit > ten && i != len-1){
        ten = unit;
        unit = -1;
      } 
    }
  }

  joltage = (ten * 10) + unit;

  return joltage;
}
