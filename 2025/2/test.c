#include <stdio.h>
#include <string.h>

int main(){
	char string[] = "123123";
	char string2[] = "123143";
	int str_len = 0;
	int half_length = 0;

	str_len = strlen(string);
	half_length = str_len/2;
	for (int k = 0; k < half_length; k++){
		printf("Primera mitad %c  ---  Segunda mitad %c\n", string[k], string[k+half_length]);
		if (string[k] != string[k+half_length]){
		}
	}

}
