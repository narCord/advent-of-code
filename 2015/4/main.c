#include <stdio.h>
#include <stdlib.h>
#include <openssl/md5.h>
#include <string.h>

//MD5(const unsigned char *d, size_t n, unsigned char *md);

int main(){
    const unsigned char input[] = "ckczppom";
    unsigned char *hash = (unsigned char*) malloc(MD5_DIGEST_LENGTH);
    int n = 1;
    int input_bytes = 9;
    char *n_str = (char *) malloc(sizeof(char) * 100);
    int zero_counter = 0;

    int increase1 = 1;
    int increase2 = 1;
    int increase3 = 1;
    int increase4 = 1;
    int increase5 = 1;
    int increase6 = 1;

    while (1){
        char *d = strdup((char *)input);

        sprintf(n_str, "%d", n);
        strcat(d, n_str);
        MD5((unsigned char*) d, input_bytes, hash);

        for (int i = 0; i < MD5_DIGEST_LENGTH; i++){
            //printf("%02x", hash[i]);
            if (hash[i] == '0') zero_counter++;
        }

        free(d);

        if (zero_counter > 4){
            printf("%d\n", n);
            exit(0);
        } 

        zero_counter = 0;

    }

    //strcat

    return 0;
}
