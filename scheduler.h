#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "linkedlist.h"

typedef struct {
	Node *head;
	Node *tail;
} ReadyQueue;

extern int active_schedulers;

void enqueueNode(Node *node);

void pushHead(Node *node);

int executeFCFS();

int executeSJF(int background);

int executeRR(int timer);

int executeAGING(int background);

int clearQueue();

#endif
