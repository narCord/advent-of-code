#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

//for (int i = 0; i < 256; i++);

typedef struct {
    char *id;
    u_int16_t value;
} Wire;

static Wire wires[256];
static char *operators[] = {"RSHIFT", "LSHIFT", "AND", "OR", "NOT"};

static int add_position = 0;

char **parse_instructions(char *line, char **instructions){
    bool long_instruction = strncmp(line, "NOT", 3) != 0;

    instructions[0] = strtok(line, " \n"); 
    instructions[1] = strtok(NULL, " \n"); 
    instructions[2] = strtok(NULL, " \n"); 
    instructions[3] = strtok(NULL, " \n"); 
    instructions[4] = strtok(NULL, " \n"); 
    if (long_instruction) instructions[5] = strtok(NULL, " \n");
    else instructions[5] = NULL;

    return instructions;
}

Wire *check_and_add_wire(const char *wire_id){
    for (int i = 0; i < add_position; i++){
        if (strcmp(wires[i].id, wire_id) == 0) return &wires[i];
    }

    wires[add_position].id = strdup(wire_id); 
    wires[add_position].value = 0; 

    return &wires[add_position++];
}

int determine_operation(char *op){
    // RSHIFT
    if (strncmp(op, operators[0], 6) == 0) return 1;
    // LSHIFT
    if (strncmp(op, operators[1], 6) == 0) return 2;
    // AND
    if (strncmp(op, operators[2], 3) == 0) return 3;
    // OR
    if (strncmp(op, operators[3], 2) == 0) return 4;
    // NOT
    if (strncmp(op, operators[4], 3) == 0) return 5;

    return 0;
}

void rshift_operation(char **instructions){
    int positions = atoi(instructions[2]);
    Wire *origin = check_and_add_wire(instructions[0]);
    Wire *dest = check_and_add_wire(instructions[4]);

    dest->value = origin->value >> positions;
}

void lshift_operation(char **instructions){}
void and_operation(char **instructions){}
void or_operation(char **instructions){}
void not_operation(char **instructions){}

int main(){
    FILE *fp = fopen("input.txt", "r");
    char line[32];

    while (fgets(line, 32, fp)){
        char **instructions = malloc(sizeof(char *) * 6); 
        instructions = parse_instructions(line, instructions);

        Wire *dest = &wires[0];
        if (strcmp(instructions[0], "NOT")){
            // instrucciones normales
            rshift_operation(instructions);
        } else {
            // instrucciones NOT
            //printf("%s\n", instructions[0]);
        }

        free(instructions);
    }

    return 0;
}
