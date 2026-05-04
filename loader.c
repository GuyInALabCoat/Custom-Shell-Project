#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "shell.h"
#include "interpreter.h"
#include "shellmemory.h"
#include "loader.h"
#include "linkedlist.h"
#include "pcb.h"
#include "scheduler.h"

// For source command only
int badCommandFileDoesNotExist() {
    printf("Bad command: File not found\n");
    return 3;
}

//////* 2.2.3 Scheduling Infrastructure *///////////////////////////
        /* Usage:
            Loads script file into program memory and runs script as a process
        */

// Executes the script in the given file:
//		Assumes that the file exists in the current directory

int source(char *script) {
	
	// Try to read script file if it exists
	FILE *p = fopen(script, "rt");
	
	// If it doesn't exist, print error  
	if (p == NULL) {
        return badCommandFileDoesNotExist();
    }
    
    int errCode = loadFromStream(p, 0);	/* Load from file pointer and
										enqueue at the end of the queue*/
    
    fclose(p);
    
	return errCode;
}

int loadFromStream(FILE *stream, int pushToFront) {
	
	// Initialize line buffer
    char line[MAX_LINE_LENGTH] = {0};
    
    // Record the memory location for the program, and initialize counter
    int programStartIndex = getCurrentMemoryIndex();
    int totalProgramLines = 0;
	
	// Write file into memory
	while (fgets(line, MAX_LINE_LENGTH - 1, stream) != NULL) {
		
		// Write opperation failed
		if (!writeProgramMemory(line)) {
			
			clearProgram(programStartIndex, totalProgramLines);
			return badCommandMessage("Shell memory full");
			
		} else {
			totalProgramLines++;
		}
	}
    
    // Create PCB struct
    PCB *pcb = createPCB(programStartIndex, totalProgramLines, programStartIndex);
    
    // Encapsulate PCB in generic Node struct
    Node *n = createNode(pcb, sizeof(*pcb));
    
    if (pushToFront) {
		pushHead(n);	// Push encapsulated PCB to the head of the queue
	} else {
		enqueueNode(n);	// Enqueue encapsulated PCB at the tail
	}
    
    // Important: createNode() creates a deep copy of the PCB struct
    // 		- We can now free the unneeded original PCB
    free(pcb);

    return 0;
}
