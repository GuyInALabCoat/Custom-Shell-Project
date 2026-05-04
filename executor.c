#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>

#include "shell.h"
#include "shellmemory.h"
#include "interpreter.h"
#include "linkedlist.h"
#include "sortlinkedlist.h"

// Parent library handling basic execution 

// Function prototypes for internal helper functions.
// Helper function body located after its corresponding main function
static char *isShellVariable(char *char_ptr);
static int isAlphanumeric(char *char_ptr);

// Displays all the available commands
int help() {

    // note the literal tab characters here for alignment
    char help_string[] = "COMMAND			DESCRIPTION\n \
help			Displays all the commands\n \
quit			Exits / terminates the shell with “Bye!”\n \
set VAR STRING		Assigns a value to shell memory\n \
print VAR		Displays the STRING assigned to VAR\n \
source SCRIPT.TXT	Executes the file SCRIPT.TXT\n \
echo {STRING | $VAR}   Prints STRING or STRING assigned to VAR\n \
my_ls                  Lists all files present in the current directory\n \
my_mkdir {STRING | $VAR}    Creates a new directory in current directory\n \
my_touch STRING        Create a new empty file in current directory if none exists\n \
my_cd STRING           Changes current directory to DIRNAME inside current directory\n \
run COMMAND CMD_ARGS   Executes command in $PATH using given arguments.";
    printf("%s\n", help_string);
    return 0;
}

// Terminates the shell with "Bye!"
int quit() {
    printf("Bye!\n");
    exit(0);
}

// Assigns a value to shell memory:

//		If variable exists -> variable is overwritten with new value
//		If variable does not exist -> 
//			variable name and value written to memory

int set(char *var, char *value) {
    mem_set_value(var, value);
    return 0;
}

// Displays the String assigned to the given variable:

//		If variable does not exist -> displays error message
//		Else displays the String value associated with the variable

int print(char *var) {
	
	// mem_get_value returns a duplicate string if the variable exists
	// else it returns NULL
	char *temp = mem_get_value(var);
	
	if (temp == NULL) {
		
		printf("Variable does not exist\n");
		
	} else {
		
		printf("%s\n", mem_get_value(var));
		
	}
	
	// Free duplicated string from heap memory
	free(temp);
	
    return 0;
}

///////////* 1.2.1 Echo command *///////////////////////////////////////////////
        /* Usage:
            1) echo + alphanumeric string:
                Displays the string on a new line and returns prompt to user.
            2) echo + $VAR:
                If VAR exists in shell memory, it is printed.
                If VAR does not exist, empty line is printed instead. 
        */
int echo(char *string) {

    // isShellVariable return value of $string if string exists in shell memory.
    // Else if not preceeded by '$', returns the original string.
    // Else returns NULL
    char *token_str = isShellVariable(string);
        
    if (token_str == NULL) {
        
        printf("\n");
            
    } else {
        // If not printing variable, print alphanumeric string
        printf("%s\n", token_str);
        free(token_str);
    }
    return 0;
}

/*  Check if variable is a shell variable, and retrieve it from memory 
    if it exists. 
		If variable is not a shell variable, return copy of
		original string.
		
******* Caller must free returned string from heap memory **************

*/
char *isShellVariable(char *char_ptr) { 
        
    // If first character is '$' then attempting to print variable from memory.
    if (*char_ptr == '$') {
        
        // Move character pointer one character forward
        char_ptr += (sizeof(char));
        
        /*  Check if variable exists in memory and retrieve its value.
            If variable doesn't exist in memory, returns NULL */
        return mem_get_value(char_ptr);
        
    } else {     
        return strdup(char_ptr);          
    }
}

//////* 1.2.3 my_ls Command *///////////////////////////////////////////////////
        /* Usage:
            my_ls prints a list of the files in the current directory.
                - numbers appear before letters
                - letters appear in alphanumeric order:
                    - Uppercase letters appear before same letter in lowercase
        */
int my_ls() {

    // Initialize directory and file pointers to NULL
    DIR *dir = NULL;
    struct dirent *dp = NULL;
        
    if ((dir = opendir(".")) == NULL) {
        printf("Error: Cannot open current directory.");
        return 1;
    }
        
    // Initialize Linked-List pointers to NULL
    Node *head = NULL;
    Node *tail = NULL;
        
    // Build a linked-list of filenames from the current directory
    while ((dp = readdir(dir)) != NULL) {
            
        // Create current node
        Node *n = createNode(dp->d_name, (100 * sizeof(char)));
            
        // If list is null, set the head and tail to the first node
        if (head == NULL) {
            
            head = n;
            tail = n;
                
        } else {
        /* Access node at tail pointer, 
        and set node->next value to current node */
            
        (*tail).next = n;
        tail = n;           // Set tail pointer to current node
            
        }
    }
        
    // Close stream to current directory
    if (closedir(dir) != 0) {
        printf("Error: Cannot close current directory.");
        return 1;
    }
    
    // Set pointers to NULL after closing streams
    dir = NULL;
    dp = NULL;
    
    // Perform MergeSort on Linked-List of filenames using custom comparator
    // to group Uppercase and lowercase letters together in alphabetical order
    head = mergeSort(head, compareStringsCustom);
    printList(head, printStrings);
        
    // Cleanup Linked-List
    destroyList(head);
    head = NULL;
    tail = NULL;
        
    return 0;
}

//////* 1.2.3 my_mkdir Command *///////////////////////////////////////////////////
        /* Usage:
            1) my_mkdir + alphanumeric string:
                creates a new directory with the given name in current directory
            2) my_mkdir + $VAR:
                creates a new directory with the value associated with the variable
                in the current directory. If variable does not exist in shell memory, error message is printed.
        */
int my_mkdir(char *dirname) {
    
    char *token_str = isShellVariable(dirname);
        
    if (token_str == NULL) {
        return badCommandMessage("my_mkdir");
    }
    
    if (!isAlphanumeric(token_str)) {
        return badCommandMessage("my_mkdir");
    }
    
    if (mkdir(token_str, 0744) == -1) {
        return badCommandMessage("my_mkdir");
    }
    
    free(token_str);
    
    return 0;
}

int isAlphanumeric(char *char_ptr) {

    if (*char_ptr == '\0') return 0;
    
    while (*char_ptr != '\0') {
        
        if (!(isalnum(*char_ptr))) {
            return 0;
        }
        
        char_ptr++;
    }
    return 1;  
}

//////* 1.2.3 my_touch Command *///////////////////////////////////////////////////
        /* Usage:
            my_touch + alphanumeric string:
                creates a new empty file in the current directory if file does not
                already exist. If file already exists, original file in not changed
                and no message is printed.
        */
int my_touch(char *filename) {

    FILE *file = fopen(filename, "a");
        
    if (file == NULL) {
            
        return badCommandMessage("error creating file");  
            
    }
        
    fclose(file);
        
    return 0;
}

//////* 1.2.3 my_cd Command *///////////////////////////////////////////////////
        /* Usage:
            my_cd + directory name:
                Changes the current directory to the given directory name.
                If the directory does not exist, error message is printed.
        */
int my_cd(char *dirname) {
    
    if (chdir(dirname) != 0) {
        
        return badCommandMessage("my_cd");
        
    }
    return 0;
}

//////* 1.2.5 run Command *///////////////////////////////////////////////////
        /* Usage:
            run COMMAND CMD_ARGS
                - forks the shell to execute command using execvp()
                - Searches the $PATH for the command before the current directory
                - Executes command using array of command line arguments
        */
int run(char **command_args) {

    // Flush all output from stdout before forking to prevent child from 
    // inheriting dirty buffer
    fflush(stdout);

    pid_t pid = fork();

    switch (pid) {
        
        case -1:    // Fork failed
        
            return badCommandMessage("fork process failed");
            
        case 0:     // Child process
            
            // Execute command using array of commandline arguments and search
            // for command in $PATH before searching current directory
            execvp(command_args[0], command_args);
            break;
            
        default:    // Parent process
            
            waitpid(pid, NULL, 0);
            break;
    }
    
    return 0;
}
