#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int contains_dupe_no_overlap(char *s){
    size_t len = strlen(s);

    for (size_t i = 0; i+1 < len; i++){
        for (size_t j = i+2; j+1 < len; j++){
            //printf("Overlap: %c, %c == %c, %c\n", s[i], s[i+1], s[j], s[j+1]);
            if (s[i] == s[j] && s[i+1] == s[j+1]) return 1; 
        }
    }

    return 0;
}

int contains_dupe_with_one_between(char *s){
    size_t len = strlen(s);
    for (size_t i = 0; i+2 < len; i++){
        //printf("Dupe: %c, %c\n", s[i], s[i+2]);
        if (s[i] == s[i+2]) return 1;
    }

    return 0;
}

int main(){
    FILE *fp = fopen("input.txt", "r");
    char *s = (char *)malloc(sizeof(char) * 17);
    int nice = 0;

    while(fgets(s, 17, fp)){
        if (contains_dupe_no_overlap(s) && contains_dupe_with_one_between(s)) nice++;
    }
    
    /*
    char *s1 = "qjhvhtzxzqqjkmpb";
    char *s2 = "xxyxx";
    char *s3 = "uurcxstgmygtbstg";
    char *s4 = "ieodomkazucvgmuy";
    printf("%s, %d, %d\n", s1, contains_dupe_no_overlap(s1), contains_dupe_with_one_between(s1));
    putchar('\n');
    putchar('\n');
    printf("%s, %d, %d\n", s2, contains_dupe_no_overlap(s2), contains_dupe_with_one_between(s2));
    putchar('\n');
    putchar('\n');
    printf("%s, %d, %d\n", s3, contains_dupe_no_overlap(s3), contains_dupe_with_one_between(s3));
    putchar('\n');
    putchar('\n');
    printf("%s, %d, %d\n", s4, contains_dupe_no_overlap(s4), contains_dupe_with_one_between(s4));
    putchar('\n');
    putchar('\n');
    */

    printf("%d\n", nice);

    return 0;
}
