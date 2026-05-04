#ifndef SHELL_MEMORY_H
#define SHELL_MEMORY_H

#define MEM_SIZE 1000

extern char *program_memory[MEM_SIZE];
int getCurrentMemoryIndex();
void setMemoryIndex(int index);
int writeProgramMemory(char *line);
char *getProgramLine(int index);
void clearProgram(int startIndex, int programLength);

void mem_init();
char *mem_get_value(char *var);
void mem_set_value(char *var, char *value);

#endif
