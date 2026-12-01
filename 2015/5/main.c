#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int contains_three_vowels(char *s){
    int vc = 0;

    for (size_t i = 0; s[i]; i++){
        switch (s[i]){
            case 'a':
                vc++;
                break;
            case 'e':
                vc++;
                break;
            case 'i':
                vc++;
                break;
            case 'o':
                vc++;
                break;
            case 'u':
                vc++;
                break;
            break;
        }
    }

    return (vc > 2) ? 1 : 0;
}

int contains_duplicate(char *s){
    for (size_t i = 0; strlen(s); i++){
        if (i == strlen(s)) break;
        if (s[i] == s[i+1]) return 1;
    }

    return 0;
}

int contains_forbidden_string(char *s){
    for (size_t i = 0; strlen(s); i++){
        if (i == strlen(s)) break;
        if (s[i] == 'a' && s[i+1] == 'b') return 0;
        if (s[i] == 'c' && s[i+1] == 'd') return 0;
        if (s[i] == 'p' && s[i+1] == 'q') return 0;
        if (s[i] == 'x' && s[i+1] == 'y') return 0;
    }

    return 1;
}

int main(){
    FILE *fp = fopen("input.txt", "r");
    char *s = (char *)malloc(sizeof(char) * 17);
    int nice = 0;

    while(fgets(s, 17, fp)){
        if (contains_three_vowels(s) && contains_duplicate(s) && contains_forbidden_string(s)) nice++;
    }
    
    /*
    char s1[] = "ugknbfddgicrmopn";
    char s2[] = "aaa";
    char s3[] = "jchzalrnumimnmaa";
    char s4[] = "haegwjzuvuyypuxy";
    char s5[] = "dvszwmarrgswjxmb";
    printf("%s, tv: %d, dup: %d, fstr: %d\n", s1, contains_three_vowels(s1), contains_duplicate(s1), contains_forbidden_string(s1));
    printf("%s, tv: %d, dup: %d, fstr: %d\n", s2, contains_three_vowels(s2), contains_duplicate(s2), contains_forbidden_string(s2));
    printf("%s, tv: %d, dup: %d, fstr: %d\n", s3, contains_three_vowels(s3), contains_duplicate(s3), contains_forbidden_string(s3));
    printf("%s, tv: %d, dup: %d, fstr: %d\n", s4, contains_three_vowels(s4), contains_duplicate(s4), contains_forbidden_string(s4));
    printf("%s, tv: %d, dup: %d, fstr: %d\n", s5, contains_three_vowels(s5), contains_duplicate(s5), contains_forbidden_string(s5));
    */

    printf("%d\n", nice);

    return 0;
}
