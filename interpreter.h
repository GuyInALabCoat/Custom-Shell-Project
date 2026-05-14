#ifndef INTERPRETER_H
#define INTERPRETER_H

int badCommandMessage(char *message);

int interpreter(char *command_args[], int args_size);

int parseCommands(char input[], int error_code);

#endif
