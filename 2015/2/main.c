#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int min(int a, int b){
    return (a < b) ? a : b;
}

int find_smallest(int f, int s, int t){
    if (f <= s && f <= t) return f;
    if (s <= f && s <= t) return s;
    if (t <= f && t <= s) return t;
}

int *find_two_smallest(int f, int s, int t){
    int *ts = (int *)malloc(sizeof(int) * 2); 

    ts[0] = find_smallest(f, s, t);
    if (ts[0] == f) ts[1] = min(s, t);
    if (ts[0] == s) ts[1] = min(f, t);
    if (ts[0] == t) ts[1] = min(f, s);

    return ts;
}

int calc_paper(int l, int w, int h){
    int s1 = l*w;
    int s2 = w*h;
    int s3 = h*l;
    int slack = find_smallest(s1, s2, s3);

    return 2 * (s1 + s2 + s3) + slack;
}

int calc_ribbon(int l, int w, int h){
    int *ts = find_two_smallest(l, w, h);
    int bow = 2 * (ts[0] + ts[1]);

    return l*w*h + bow;
}

int main(){
    FILE *fp = fopen("input.txt", "r"); 
    char buf[16];
    long long paper_sum = 0;
    long long ribbon_sum = 0;

    while (fgets(buf, 16, fp)){
        int l = 0;
        int w = 0;
        int h = 0;
        
        l = atoi(strtok(buf, "x")); 
        w = atoi(strtok(NULL, "x")); 
        h = atoi(strtok(NULL, "x")); 

        ribbon_sum += calc_ribbon(l, w, h);
        paper_sum += calc_paper(l, w, h); 
    }

    printf("Wrapping paper: %lld\n", paper_sum);
    printf("Ribbon: %lld\n", ribbon_sum);

    return(EXIT_SUCCESS);
}
