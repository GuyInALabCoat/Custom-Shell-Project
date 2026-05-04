#ifndef LOADER_H
#define LOADER_H

#define MAX_LINE_LENGTH 100

int source(char *script);

int loadFromStream(FILE *stream, int pushToFront);

#endif
