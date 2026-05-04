#include <stdlib.h>

#include "pcb.h"
#include "shellmemory.h"

int PID_COUNTER = 10000;

PCB* createPCB(int start, int length, int programIndex) {
	
	PCB *pcb = malloc(sizeof(PCB));
	if (!pcb) return NULL;
	
	
	pcb->pid = PID_COUNTER;
	pcb->start = start;
	pcb->length = length;
	pcb->programIndex = start;
	pcb->jobLengthScore = length;
	pcb->process_timer = 1;		/* Default: number of instructions a 
								   process can run in Round Robin 
								   scheduling */ 
	
	PID_COUNTER++;
	
	return pcb;
	
}

// Clears the instructions from memory for a given PCB 
void terminateProcess(PCB *pcb) {
	
	clearProgram(pcb->start, pcb->length);
	
}

int comparePCBs(void *a, void *b) {
	
	PCB *pcbA = (PCB *)a;
	PCB *pcbB = (PCB *)b;
	
	return (pcbA->jobLengthScore - pcbB->jobLengthScore);
	
}
