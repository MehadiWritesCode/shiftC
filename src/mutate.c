// src/mutate.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


//random value generator
void init_mutator(){
    srand(time(NULL));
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

    return mutated_buffer;


}


void inject_junk_code(FILE *output_file){
      int r = rand() % 3;

      if(r == 0)
        fprintf(output_file,"    volatile int _junk_%d = %d + %d;\n",rand() % 100, rand() % 50, rand()%25);
      
      else{
        fprintf(output_file,"   for(int _dummy_%d = 0; _dummy_%d < 0; _dummy_%d++);\n",rand() % 100,rand() % 100, rand()%100);
        fprintf(output_file,"   {\n");
        fprintf(output_file,"       if(result != %d || result != %d || result != %d){\n",rand() % 100,rand() % 100, rand()%100);
        fprintf(output_file,"           printf(\"you won\\n\");\n");
        fprintf(output_file,"          }\n");
        fprintf(output_file,"   }\n");
      }
}

