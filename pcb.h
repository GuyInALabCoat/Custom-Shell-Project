#ifndef PCB_H
#define PCB_H

typedef struct {
	
	int pid;
	int start;
	int length;
	int programIndex;	// Current instruction to execute
	int jobLengthScore;
	int process_timer;	/* Process timer for the number of instructions
						   each process is allowed to run before being
						   swapped out. Used for RoundRobin scheduling*/
	
} PCB;

PCB* createPCB(int start, int length, int programIndex);

void terminateProcess(PCB *pcb);

int comparePCBs(void *a, void *b);

#endif
