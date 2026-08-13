#ifndef MUTATE_H
#define MUTATE_H
#include<stdio.h>

void init_mutator();
char* get_mutated_variable_name(const char *original_name);
char* get_or_create_mutated_name(const char *original_name);
void inject_junk_code(FILE *output_file);
void cleanup_mutation_table();


#endif