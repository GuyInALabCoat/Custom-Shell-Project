#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shell.h"
#include "shellmemory.h"
#include "executor.h"
#include "loader.h"
#include "scheduler.h"

int MAX_ARGS_SIZE = 7;

typedef enum {
	POLICY_INVALID = 0,
	POLICY_FCFS,
	POLICY_SJF,
	POLICY_RR,
	POLICY_RR30,
	POLICY_AGING
} policy_t;

static int badCommand() {
    printf("Unknown Command\n");
    return 1;
}

// Utility function to print various error messages depending on the error
// It is the caller's responsibility to provide the error message
int badCommandMessage(char *message) {
    printf("Bad command: %s\n", message);
    return 1;
}

// Interpret commands and their arguments

// All commands are case sensitive
// If the user inputs an unsupported command, 
// the shell displays "Unknown command."
int interpreter(char *command_args[], int args_size) {
    int i;

    if (args_size < 1 || args_size > MAX_ARGS_SIZE) {
        return badCommand();
    }

    for (i = 0; i < args_size; i++) {   // terminate args at newlines
        command_args[i][strcspn(command_args[i], "\r\n")] = 0;
    }

    if (strcmp(command_args[0], "help") == 0) {
        //help
        if (args_size != 1)
            return badCommand();
        return help();

    } else if (strcmp(command_args[0], "quit") == 0) {
        //quit
        if (args_size != 1) {
            return badCommand();
        }
        
        return quit();

    } else if (strcmp(command_args[0], "set") == 0) {
        //set
        if (args_size != 3)
            return badCommand();
        return set(command_args[1], command_args[2]);

    } else if (strcmp(command_args[0], "print") == 0) {
        //print
        if (args_size != 2)
            return badCommand();
        return print(command_args[1]);

    } else if (strcmp(command_args[0], "source") == 0) {
        //source
        if (args_size != 2)
            return badCommand();
        
		// Load program into memory, create PCB, and enqueue PCB
        int loadStatus = source(command_args[1]);
        
        if (loadStatus != 0) {	// Load failed
			
			// Clear ready queue because file couldn't be loaded
			return clearQueue();
		}
		
		// File loaded successfully -> execute PCBs
		return executeFCFS();
        
    } else if (strcmp(command_args[0], "echo") == 0) {
        //echo
        if (args_size != 2) {       // If one token string not given, print error message
            return badCommandMessage("echo accepts only one token string or one variable");
        }
        return echo(command_args[1]);
        
    } else if (strcmp(command_args[0], "my_ls") == 0) {
        // my_ls
        if (args_size != 1) {
            // my_ls doesn't take any arguments, if arguments given, print error.
            return badCommandMessage("my_ls does not take any arguments");
        }
        return my_ls();
        
    } else if (strcmp(command_args[0], "my_mkdir") == 0) {
        // my_mkdir
        
        if (args_size != 2) {
            // my_mkdir takes only one token string for a filename.
            return badCommandMessage("my_mkdir");
        }
        return my_mkdir(command_args[1]);
                
    } else if (strcmp(command_args[0], "my_touch") == 0) {
        // my_touch
        if (args_size != 2) {
        // my_touch takes only one token string for a filename.
            return badCommandMessage("my_touch accepts only one alphanumeric string for a filename.");
        }
        return my_touch(command_args[1]);
          
    } else if (strcmp(command_args[0], "my_cd") == 0) {
        // my_cd
        if (args_size != 2) {
        // my_cd takes only one token string for a directory name.
            return badCommandMessage("my_cd");
        }
        return my_cd(command_args[1]);
        
    } else if (strcmp(command_args[0], "run") == 0) {
        
        // move pointer forward to the function to execute and the arguments.
        // command_args++;
        
        run(&command_args[1]);
        
    } else if (strcmp(command_args[0], "exec") == 0) {
		// exec
		
		int background = 0;
		int mt_flag = 0;
		
		// Peel flags from the end
		while (args_size > 2) {
			if (strcmp(command_args[args_size - 1], "MT") == 0) { mt_flag = 1; args_size--; }
			else if (strcmp(command_args[args_size - 1], "#") == 0) { background = 1; args_size--; }
			else break;
		}
        
        // After removing flags, last argument must be the policy
        policy_t policy = POLICY_INVALID;
        
        if (strcmp(command_args[args_size - 1], "FCFS") == 0) policy = POLICY_FCFS;
        else if (strcmp(command_args[args_size - 1], "SJF") == 0) policy = POLICY_SJF;
        else if (strcmp(command_args[args_size - 1], "RR") == 0) policy = POLICY_RR;
        else if (strcmp(command_args[args_size - 1], "RR30") == 0) policy = POLICY_RR30;
        else if (strcmp(command_args[args_size - 1], "AGING") == 0) policy = POLICY_AGING;
        
        // Validate argument array size
        if (args_size < 3 || args_size > 5) {
			return badCommandMessage("exec: incorrect number of program arguments.");
		}
		
		// Validate that no two programs share the same name
        for (int prog_i = 1; prog_i < args_size - 2; prog_i++) {
        
            for (int prog_j = prog_i + 1; prog_j < args_size - 1; prog_j++) {
            
                if (strcmp(command_args[prog_i], command_args[prog_j]) == 0) {
                    
                    return badCommandMessage("exec: duplicate program names are not allowed.");     
                }
            }
        }
        
        // Load programs into memory and enqueue PCBs
        int loadStatus = 0;
        
        for (int i = 1; i < args_size - 1; i++) {
			
			loadStatus = source(command_args[i]);
			
			if (loadStatus != 0) {	// Load failed
				
				// Clear ready queue because some file couldn't be loaded
				return clearQueue();
			}
		}
		
		//If background, load the rest of input as a PCB and schedule at the front
        if (background) {
			
			loadStatus = loadFromStream(stdin, 1);
			
			if (loadStatus != 0) {
				return clearQueue();
			}
		}
		
		if (mt_flag) {
			int timer = (policy == POLICY_RR30) ? 30 : 2;
		}
		
		if (active_schedulers > 0) {
			   /* If true, then exec is encountered inside a background 
			   process or in multithreading. Therefore programs are 
			   already being handled by workers or the background process
			   -> just return */
			return 0;
		}
        
        switch (policy) {
			case POLICY_FCFS:
				
				return executeFCFS();
				break;
				
			case POLICY_SJF:
			
				return executeSJF(background);
				break;
				
			case POLICY_RR:
			
				return executeRR(2);
				break;
				
			case POLICY_RR30:
			
				return executeRR(30);
				break;
				
			case POLICY_AGING:
				
				return executeAGING(background);
				break;
				
			default:
				clearQueue();
				return badCommandMessage("Invalid policy name. Expect FCFS, SJF, RR, RR30, or AGING.");
		}
        
    } else {
        return badCommand();   
    }
}

//////* 1.2.4 One-liners *///////////////////////////////////////////////////
        /* Implemented One-liners using pointers to recursively parse input array. User input will not exceed 1000 characters
        */
int parseCommands(char input[], int error_code) {

    char *ptr = input;
    
    // Base case: no command is entered
    if (*ptr == '\0' || *ptr == '\n') return error_code;

    char tmp[1001];		// tmp contains characters from a single word
    char *arguments[500] = {NULL};	// contains the words in a single command
    int argument_counter = 0;	
    int argument_length = 0;
    int incompleteCommand = 1;
    
    
// Loop pointer over input until command is complete or line terminator is reached
    while (*ptr != '\n' && *ptr != '\0' && incompleteCommand) {
    
        switch(*ptr) {
            
            case ' ':
            
				// If not terminating an argument, skip this additional 
				// whitespace and continue from the while loop
				if (argument_length == 0) {
					ptr++;
					continue;
				}
				
				/*	Else, when reaching whitespace, a word is complete
				 * 		- Append a string terminator to the argument and
				 * 		  add it to the array holding current arguments
				 * 		- Move the pointer forward and reset 
				*/
                tmp[argument_length] = '\0';
                arguments[argument_counter] = strdup(tmp);
                argument_counter++;
                ptr++;
                argument_length = 0;
                break;
                
            /* When a semi-colon is reached, a command is complete.
               Move the pointer forward to the next command 
               and break the loop to evaluate the command
            */
            case ';':
                ptr++;
                incompleteCommand = 0;
                break;
                
            /* Default case: in the middle of a word.
               Append character to tmp array holding word characters
               and move pointers forward to receive next characters
            */
            default:
                tmp[argument_length] = *ptr;
                argument_length++;
                ptr++;
                break;
        }     
    }
    
    // When at the end of a command, append a string terminator to last word
    if (argument_length > 0) {
        
        tmp[argument_length] = '\0';
        arguments[argument_counter] = strdup(tmp);
        argument_counter++;
        
    }
    
    // If not an empty command
    if (argument_counter != 0) {
    
		// Evaluate command and update error code flag if it returns an error
		int code = interpreter(arguments, argument_counter);
    
		if (code != 0) {
			error_code = code;
		}
    
		// After execution, free memory assigned to argument strings
		for (int i = 0; i < argument_counter; i++) {
			free(arguments[i]);
		}
	}
    
    return parseCommands(ptr, error_code);
   
}
