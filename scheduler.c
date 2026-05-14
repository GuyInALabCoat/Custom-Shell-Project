#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>

#include <stdio.h>

#include "interpreter.h"
#include "scheduler.h"
#include "pcb.h"
#include "shellmemory.h"
#include "sortlinkedlist.h"

// Helper function to sort the ready queue
void sortQueue(int background);

void printReadyQueue();

// Global variables
int active_schedulers = 0;

int shutdown = 0;

typedef enum {
	PROCESS_TERMINATED, 
	PROCESS_ENQUEUE_TAIL,
	PROCESS_ENQUEUE_INSERT
} process_status;


ReadyQueue queue = { .head = NULL, .tail = NULL };

void enqueueNode(Node *node) {
	
	if (node == NULL) return;
	
	if (node->next != NULL) node->next = NULL;
	
	if (queue.head == NULL) {
		queue.head = queue.tail = node;
	} else {
		queue.tail->next = node;
		queue.tail = node;
	}
}

void pushHead(Node *node) {
	
	if (node == NULL) return;
	
	node->next = queue.head;
	queue.head = node;
	
	if (queue.tail == NULL) {
		queue.tail = node;
	}
}

void repairTailPointer() {
	
	Node *temp = queue.head;
	
	if (temp == NULL) {
		queue.tail = NULL;
	} else {
		// Advance temp pointer until the end of the queue
		while (temp->next != NULL) {
			temp = temp->next;
		}
		queue.tail = temp;
	}	
}

void ageAllProcessesInQueue() {
	
	Node *temp = queue.head;
	
	while (temp != NULL) {
		
		PCB *pcb = (PCB *)temp->data;
		
		if (pcb->jobLengthScore > 0) {
			pcb->jobLengthScore--;
		}
		temp = temp->next;
	}
}


int loopOverPCBs(process_status (*policy)(PCB *, int *)) {
	
	// printReadyQueue();
	
	int errCode = 0;
		
	active_schedulers++;
	
	// While ready queue is not empty
	while (queue.head) {
		
		Node *n = popHead(&queue.head);
		
		if (queue.head == NULL) {
			queue.tail = NULL;
		}
		
		PCB *pcb = (PCB *)n->data;
		
		// Default process status. Used to clear queue 
		process_status status = PROCESS_TERMINATED;
		
		// If given an executing policy; execute that policy
		if (policy != NULL) {
			status = policy(pcb, &errCode);
		}
		
		if (status == PROCESS_TERMINATED) {
			
			// Clear pcb from program memory
			terminateProcess(pcb);
			destroyNode(n);
			
		} else if (status == PROCESS_ENQUEUE_TAIL) {
			
			enqueueNode(n);
			
		} else if (status == PROCESS_ENQUEUE_INSERT) {
			
			// Age all processes currently in queue
			ageAllProcessesInQueue();
			
			// Insert node into aged queue
			queue.head = insertNode(queue.head, n, comparePCBs);
			
			repairTailPointer();
		}
		
	}
		
	active_schedulers--;
	
	return errCode;
}

process_status FCFS(PCB *pcb, int *errCode) {
	
	while (pcb->programIndex < pcb->start + pcb->length) {
			
		*errCode = parseCommands(getProgramLine(pcb->programIndex), 0);		
		pcb->programIndex++;	
	}
	return PROCESS_TERMINATED;
}

process_status RR(PCB *pcb, int *errCode) {
	
	// Run Round-Robin execution with the set process timer
	for (int i = 0; i < pcb->process_timer; i++) {
		
		if (pcb->programIndex < pcb->start + pcb->length) {
			
			*errCode = parseCommands(getProgramLine(pcb->programIndex), 0);
			
			pcb->programIndex++;
		
		} else {
			return PROCESS_TERMINATED;
		}
	}
	
	// If all lines are executed, return process terminated flag
	return (pcb->programIndex >= pcb->start + pcb->length) ? PROCESS_TERMINATED : PROCESS_ENQUEUE_TAIL;
}

process_status AGING(PCB *pcb, int *errCode) {
	
	// Executes 1 line from the process
	if (pcb->programIndex < pcb->start + pcb->length) {
		
		*errCode = parseCommands(getProgramLine(pcb->programIndex), 0);
		
		pcb->programIndex++;
	}
	
	// If all lines are executed, return process terminated flag
	// Else return process insert flag
	return (pcb->programIndex >= pcb->start + pcb->length) ? PROCESS_TERMINATED : PROCESS_ENQUEUE_INSERT;
}


//////* 2.2.2 exec Command with FCFS *///////////////////////////////
        /* Usage:
            exec prog1 [prog2] [prog3] FCFS 
				- Executes up to 3 concurrent programs according to First-Come, First-Served scheduling policy
        */
int executeFCFS() {
	return loopOverPCBs(FCFS);
}

//////* 2.2.3 exec Command with SJF *///////////////////////////////
        /* Usage:
            execute concurrent programs according to SJF
				- sorts ready queue in order of increasing job length
				- then executes queue in FCFS order
        */
int executeSJF(int background) {
	
	sortQueue(background);
	
	return loopOverPCBs(FCFS);
	
}

//////* 2.2.3 exec Command with RR *///////////////////////////////
        /* Usage:
            execute concurrent programs according to RR
				- sets process timer for each process in queue
				- then executes queue according to RR policy
				- valid for default RR and RR30 policies
        */
int executeRR(int timer) {
	
	// Set the process timer for every process in the queue to the 
	// given timer
	
	Node *temp = queue.head;
	while (temp != NULL) {
		((PCB *)temp->data)->process_timer = timer;
		temp = temp->next;
	}
	
	return loopOverPCBs(RR);
	
}

int executeAGING(int background) {
	
	sortQueue(background);
	
	return loopOverPCBs(AGING);
}

void sortQueue(int background) {
	
	if (background && queue.head != NULL) {
		
		Node *temp = queue.head;
		queue.head = queue.head->next;
		temp->next = NULL;
		
		queue.head = mergeSort(queue.head, comparePCBs);
		repairTailPointer();
		pushHead(temp);
		
	} else {
		queue.head = mergeSort(queue.head, comparePCBs);
		repairTailPointer();
	}
		
}

void printReadyQueue() {
	
	Node *n = queue.head;
	
	while(n != NULL) {
		
		PCB *pcb = (PCB *)n->data;
		
		printf("%d\n", pcb->pid);
		
		for (int i = pcb->start; i < pcb->start + pcb->length; i++) {
			
			printf("%s\n", getProgramLine(i));
			
		}
		
		n = n->next;	
	}
}

int clearQueue() {
	
	loopOverPCBs(NULL);
	
	// Reset memory index
	setMemoryIndex(0);
	
	return 0;
	
}
