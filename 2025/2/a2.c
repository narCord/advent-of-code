// formato numero1-numero2,numero1-numero2,numero1-numero2
// invalid ID mismo numero repetido, ej 55, 6565, 123123
// encontrar suma de todas las IDs validas de cada rango
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

char **tokenize(const char*, int*);

int main()
{
    FILE *fp;
    char *line = NULL;
    char **range_tokens;
    char *id_tokens;
    char *lower;
    char *upper;
    char str_to_eval[20];
    size_t n = 0;
    int token_counter = 0;
    int str_len = 0;
    int half_length = 0;
    long long total_sum = 0;
    bool is_invalid = true;
    long lower_lim = 0, upper_lim = 0;

    fp = fopen("input", "r");
    getline(&line, &n, fp);
    range_tokens = tokenize(line, &token_counter);

    for (int i = 0; i < token_counter; i++){
	lower = strtok(range_tokens[i], "-");
	upper = strtok(NULL, "-");
	lower_lim = atol(lower);
    	upper_lim = atol(upper);
	for (long j = lower_lim; j <= upper_lim; j++){	
	    sprintf(str_to_eval, "%ld", j);
	    str_len = strlen(str_to_eval);
	    half_length = str_len/2;
	    is_invalid = true;
	    if (str_len % 2 == 0){
	        for (int k = 0; k < half_length; k++){
		    if (str_to_eval[k] != str_to_eval[k+half_length]){
		    	is_invalid = false;
		    	break;
		    }
	    	}
	    }
	    for (int k = 1; k < half_length; k++){
		for (int l = k; l < k; l++){
		    if (str_to_eval[l] != str_to_eval[l-k]){
			is_invalid = false;
			break;
		    }
		}
	    }
	    if (is_invalid){
		total_sum += j;
	    }
	}
    }

    printf("Total sum %lld\n", total_sum);

    fclose(fp);
    free(line);

    return 0;
}

// ssize_t getline(char **lineptr, size_t *n, FILE *stream);
char **tokenize(const char *cmd, int *counter){
    char *cmd_aux;
    char *tok;
    char **tokens;

    *counter = 0;
    cmd_aux = strdup(cmd);

    tok = strtok(cmd_aux, ",");
    while(tok != NULL){
    (*counter)++;
	tok = strtok(NULL, ",");
    }
    
    free(cmd_aux);
    cmd_aux = strdup(cmd);
    
    tokens = malloc(((*counter) + 1) * sizeof(char *));
    tokens[*counter] = NULL;

    tokens[0] = strtok(cmd_aux, ",");
    for (int i = 1; i < *counter; i++){
	tokens[i] = strtok(NULL, ",");
    }

    return tokens;
}
