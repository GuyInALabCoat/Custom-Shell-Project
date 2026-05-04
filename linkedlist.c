#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "linkedlist.h"

// Generic function to create linked-lists
Node* createNode(void *data, int size) {
	
    Node *n = malloc(sizeof(Node));
    
    // If first malloc fails, return NULL
    if (!n) return NULL;
    
    n->data = malloc(size);
    
    // If the second malloc fails, free Node memory and return NULL
    if (!n->data) {
		free(n);
		return NULL;
	}
    
    // If both mallocs succeed, safely copy data
    memcpy(n->data, data, size);
    n->next = NULL;
    return n;
} 

void destroyList(Node *head) {
    while (head) {
        Node *temp = head->next;
        free(head->data);
        free(head);
        head = temp;
    }
}

void destroyNode(Node *node) {
	if (node == NULL) return;
	
	free(node->data);
	free(node);
	
}

Node* popHead(Node **headReference) {
	
	// Check if list is empty
	if (headReference == NULL || *headReference == NULL) {
		return NULL;
	}
	
	Node *temp = *headReference;
	
	// Move the head pointer to the next node in the list
	*headReference = (*headReference)->next;
	
	temp->next = NULL;
	
	return temp;
	
}

// Function for printing generic Linked-Lists
void printList(Node *head, void (*fptr)(void *)) {
    while (head) {
        (*fptr)(head->data);
        head = head->next;
    }
}

// Helper function for printing string lists
void printStrings(void *s) {
	printf("%s\n", (char *)s);
}
