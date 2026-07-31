// src/ir.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// for variable name & value
typedef struct {
    char *name;
    int value;
} Symbol;

/* Dynamic symbol table */
Symbol *symbols = NULL;
int symbol_count = 0;
int symbol_capacity = 10;

void int symbol_table(){
    symbols = malloc(sizeof(Symbol) * symbol_capacity);
    if (!symbols) {
        fprintf(stderr, "Error: memory allocation failed\n");
        exit(1);
    }
}