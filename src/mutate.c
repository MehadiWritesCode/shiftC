// src/mutate.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


typedef struct {
    char *original;
    char *mutated;
}MutationEntry;

static MutationEntry *mutation_table = NULL;
static int mutation_count = 0;
static int mutation_capacity = 10;
static int junk_counter = 0;
//random value generator
void init_mutator(){
    srand(time(NULL));
    
    mutation_table = malloc(sizeof(MutationEntry) * mutation_capacity);
    if(!mutation_table){
        fprintf(stderr, "Error: mutation table allocation failed\n");
        exit(1);
    }
}

char* get_mutated_variable_name(const char *original_name){
    
    char *prefixes[] = {"result","cgpa","mehedi","section","batch","fee","address","zilla","salary","color_value"};
    int prefix_idx = rand() % 10;

    int max_len = strlen(prefixes[0]);
    for (int i = 1;  i < 10; i++){
        
        if (max_len < strlen(prefixes[i]))
        max_len = strlen(prefixes[i]);
    }

    int estimated_size = max_len + 5 + 1 + strlen(original_name) + 1;
    char *mutated_buffer = malloc(estimated_size);

    if(!mutated_buffer){
        fprintf(stderr,"Error: Memory allocation failed in mutator!\n");
        exit(1);
    }
    
    snprintf(mutated_buffer,estimated_size,"%s_%03d_%s",prefixes[prefix_idx],rand()%1000,original_name);
    return mutated_buffer;


}


char *get_or_create_mutated_name(const char *original_name){
   for( int i = 0 ; i < mutation_count ;i++){
     if ( strcmp(mutation_table[i].original,original_name) == 0)
        return mutation_table[i].mutated;
    }
    if (mutation_count >= mutation_capacity){
        mutation_capacity *= 2;
        MutationEntry *tmp = realloc(mutation_table,sizeof(MutationEntry) * mutation_capacity);
        if(!tmp){
            fprintf(stderr, "Error: mutation table realloc failed\n");
            exit(1);
        }

        mutation_table = tmp;
    }

    char *new_name = get_mutated_variable_name(original_name);
    mutation_table[mutation_count].original = strdup(original_name);
    mutation_table[mutation_count].mutated = new_name;

    mutation_count++;
    return new_name;
       
}


void inject_junk_code(FILE *output_file){

      fprintf(output_file,"\n\n\n");
      fprintf(output_file,"// junk code-----------------------------------------\n");
      int id = junk_counter++;
      int r = rand() % 3;

      fprintf(output_file,"     int result_%d = %d;\n",id,rand()%10);

      if(r == 0)
        fprintf(output_file,"    volatile int _junk_%d = %d + %d;\n",rand() % 100, rand() % 50, rand()%25);
      
      else{
        fprintf(output_file,"    for(int _dummy_%d = 0; _dummy_%d < 0; _dummy_%d++);\n",id,id,id);
        fprintf(output_file,"      {\n");
        fprintf(output_file,"        if(result_%d != %d || result_%d != %d || result_%d != %d){\n",id,rand() % 100,id,rand() % 100,id, rand()%100);
        fprintf(output_file,"           printf(\"you won\\n\");\n");
        fprintf(output_file,"          }\n");
        fprintf(output_file,"      }\n\n\n");
      }
      fprintf(output_file,"// -----------------------------------------\n");
}



void cleanup_mutation_table(){
    for (int i = 0; i < mutation_count; i++){
        free(mutation_table[i].original);
        free(mutation_table[i].mutated);
    }
    free(mutation_table);
}