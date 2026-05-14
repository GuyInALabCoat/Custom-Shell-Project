#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include <unistd.h>

#include "shell.h"
#include "interpreter.h"
#include "shellmemory.h"

void handleUserInput(int errorCode, char *userInput);

// Start of everything
int main(int argc, char *argv[]) {
    printf("Shell version 1.5 created Dec 2025\n");

    char prompt = '$';  				// Shell prompt
    char userInput[MAX_USER_INPUT];		// user's input stored here
    int errorCode = 0;					// zero means no error, default
	
    //init user input
    for (int i = 0; i < MAX_USER_INPUT; i++) {
        userInput[i] = '\0';
    }
    
    //init shell memory
    mem_init();


///////* 1.2.2 Enhance batch mode execution *///////////////////////////////////
    // Check if shell is being run in interactive or batch mode
    // Non-zero if in interactive mode
    // Zero if in batch mode
    int mode = isatty(STDIN_FILENO);
    
    // Non-zero in interactive mode
    while (mode != 0) {							
        printf("%c ", prompt);
        
        // Get user commands one at a time from the terminal
        fgets(userInput, MAX_USER_INPUT-1, stdin);
        
        // Extracted common code to helper function
        handleUserInput(errorCode, userInput); 
    }
    
    // Zero in batch mode
    if (mode == 0) {
        
        // In batch mode, read from file until EOF is reached, then terminate
        while (fgets(userInput, MAX_USER_INPUT-1, stdin) != NULL) {
        
            handleUserInput(errorCode, userInput);        
        }
    }
    
    return 0;
}

// Helper function to handle input in interactive mode and batch mode
void handleUserInput(int errorCode, char *userInput) {
	
    errorCode = parseCommands(userInput, 0);
    if (errorCode == -1) exit(99);	// ignore all other errors
    
    
    memset(userInput, 0, sizeof(userInput));	// Clear user input buffer
}
