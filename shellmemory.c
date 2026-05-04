#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <pthread.h>

#include "shellmemory.h"

struct memory_struct {
    char *var;
    char *value;
};

struct memory_struct shellmemory[MEM_SIZE];

pthread_mutex_t mem_mutex = PTHREAD_MUTEX_INITIALIZER;

////// Program Memory //////////////////////////////////////////////////

// Shared array holding program source code in memory,
// with every element set to '\0'
char *program_memory[MEM_SIZE] = {0};

// Next available memory index
int memory_index = 0;

int getCurrentMemoryIndex() {
	return memory_index;
}

void setMemoryIndex(int index) {
	memory_index = index;
}

// If space is available, write given line into program memory
int writeProgramMemory(char *line) {
	
	pthread_mutex_lock(&mem_mutex);
	
	if (memory_index >= MEM_SIZE) {
		
		pthread_mutex_unlock(&mem_mutex);
		
		return 0;		// Memory is full
	}
	
	program_memory[memory_index] = strdup(line);
	memory_index++;
	
	pthread_mutex_unlock(&mem_mutex);
	return 1;			// Line successfully written into memory
}

// Get program line at given memory index
char *getProgramLine(int index) {
	
	// index out of bounds
	if (index < 0 || index >= MEM_SIZE) {
		return NULL;
	}
	
	pthread_mutex_lock(&mem_mutex);
	
	char * program_line = program_memory[index];
	
	pthread_mutex_unlock(&mem_mutex);
	
	return program_line;
}

// Clears program lines from memory
void clearProgram(int startIndex, int programLength) {
	
	pthread_mutex_lock(&mem_mutex);
	
	for (int i = startIndex; i < startIndex + programLength; i++) {
		free(program_memory[i]);
		program_memory[i] = NULL;
	}
	
	pthread_mutex_unlock(&mem_mutex);
}

////// Variable Memory /////////////////////////////////////////////////

// Helper functions
int match(char *model, char *var) {
    int i, len = strlen(var), matchCount = 0;
    for (i = 0; i < len; i++) {
        if (model[i] == var[i]) matchCount++;
    }
    if (matchCount == len) {
        return 1;
    } else return 0;
}

// Shell memory functions

void mem_init(){
	
	pthread_mutex_lock(&mem_mutex);
	
    int i;
    for (i = 0; i < MEM_SIZE; i++){		
        shellmemory[i].var   = strdup("none");
        shellmemory[i].value = strdup("none");
    }
    
    pthread_mutex_unlock(&mem_mutex);
}

// Set key value pair
void mem_set_value(char *var_in, char *value_in) {
	
	pthread_mutex_lock(&mem_mutex);
	
    int i;

    for (i = 0; i < MEM_SIZE; i++){
        if (strcmp(shellmemory[i].var, var_in) == 0){
			free(shellmemory[i].value);
            shellmemory[i].value = strdup(value_in);
            
            pthread_mutex_unlock(&mem_mutex);
            
            return;
        } 
    }

    //Value does not exist, need to find a free spot.
    for (i = 0; i < MEM_SIZE; i++){
        if (strcmp(shellmemory[i].var, "none") == 0){
			
			free(shellmemory[i].var);
			free(shellmemory[i].value);
			
            shellmemory[i].var   = strdup(var_in);
            shellmemory[i].value = strdup(value_in);
            
            pthread_mutex_unlock(&mem_mutex);
            
            return;
        } 
    }
    
    pthread_mutex_unlock(&mem_mutex);

    return;
}

//get value based on input key
char *mem_get_value(char *var_in) {
	
	pthread_mutex_lock(&mem_mutex);
	
    int i;

    for (i = 0; i < MEM_SIZE; i++){
        if (strcmp(shellmemory[i].var, var_in) == 0){
			
			char *copy = strdup(shellmemory[i].value);
			
			pthread_mutex_unlock(&mem_mutex);
			
            return copy;
        } 
    }
    
    pthread_mutex_unlock(&mem_mutex);
    
    return NULL;
}
