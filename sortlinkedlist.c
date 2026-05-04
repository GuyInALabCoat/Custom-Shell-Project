#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "linkedlist.h"
#include "sortlinkedlist.h"

/*  Custom comparator to sort characters using ASCII values but with letters
    together in alphabetical order (i.e., 0123456789AaBbCc etc.) 
        Usage:
            returns a negative integer if a < b
            else returns an int >= 0
*/
int compareCharCustom(char a, char b) {
    
    /* To first compare characters alphabetically, first cast both 
    to lowercase and compare */
    char l1 = tolower(a);
    char l2 = tolower(b);
    
    // If both lowercase characters are not the same, sort using ASCII order
    if (l1 != l2) {
        return (l1 - l2);
    }
    
    // If they are the same, then uppercase letters come before lowercase ones
    return (a - b);
}

// Compare string character by character using compareCharCustom()
int compareStringsCustom(void *a, void *b) {

	char *stringA = (char *)a;
	char *stringB = (char *)b;
	
	// Loop until we hit the end of either string
    while (*stringA != '\0' && *stringB != '\0') {
    
        int diff = compareCharCustom(*stringA, *stringB);
    
        if (diff != 0) {
            
            return diff;
            
        } else {
        
        stringA++;	// Move to the next character in the string
        stringB++;	// Move to the next character in the string
        
        } 
    }
    
    // Either string terminated, therefore return the difference
    // between a character and the string terminator '\0'
    return compareCharCustom(*stringA, *stringB);
}

/*  Split a linked-list into two halves. 
    Returns a pointer to the second half of the list */
Node *splitLinkedList(Node *head) {

    
    Node *slowpointer = head;
    Node *fastpointer = head->next;		// Start fastpointer one step ahead
    
    /*  Move the pointers through the list, until the fastpointer reaches the end.
        When the fastpointer reaches the end, the slowpointer should be at the
        end of the first half of the list. Then break the list after the
        slow pointer 
        */
    while (fastpointer != NULL && fastpointer->next != NULL) {
		slowpointer = slowpointer->next;
        fastpointer = fastpointer->next->next;
    }
    
    // Break Linked-List in half 
    Node *temp = slowpointer->next;
    slowpointer->next = NULL;
    return temp;
}

// Implemented Merge algorithm using pseudocode with modifications,
// found at https://www.baeldung.com/cs/merge-sort-linked-list

// Takes as input two lists, and merges them together in sorted order
Node *mergeLinkedList(Node *left, Node *right, int (*comparator)(void *, void *)) {

    Node *new_list = NULL;
    Node *tail = NULL;
    
    while (left != NULL && right != NULL) {
        
        Node *next_node = NULL;
    
        // If the left filename comes first in alphabetical order, 
        // add the left node to the new list
        
        if (comparator(left->data, right->data) <= 0) {
            
            next_node = left;
            left = left->next;   
            
        } else {
        // The right filename comes first in alphabetical order,
        // thus add the right node to the new list
            next_node = right;
            right = right->next;
        
        }
        
        // If the new list is not empty, append the node to the list
        if (tail != NULL) {
            
            tail->next = next_node;
            tail = next_node;
            
        } else {
        // Initialize the head of the new list
            new_list = next_node;
            tail = next_node;
        
        }
    }
    
    // The right list is NULL, 
    // therefore append the rest of the left list to the new list
    if (left != NULL) {
    
        tail->next = left;
    
    } else {
    // Else the left list is NULL,
    // therefore append the rest of the right list to the new list
    
        tail->next = right;
    
    }

    // return the new list
    return new_list;
}

Node *mergeSort(Node *head, int (*comparator)(void *, void *)) {

    // Base case where the list is either empty or has only one node
    if (head == NULL || head->next == NULL) {
        return head;
    }
    
    // Set pointers to the left and right half of the list
    Node *left_list = head;
    Node *right_list = splitLinkedList(head);
    
    // Recursively sort each half
    left_list = mergeSort(left_list, comparator);
    right_list = mergeSort(right_list, comparator);
    
    // Merge both halves back together
    return mergeLinkedList(left_list, right_list, comparator);
}

// Inserts Node into sorted linked-list
Node *insertNode(Node *head, Node *node, int (*comparator)(void *, void *)) {
	
	// Base case: node is NULL
	if (node == NULL) return head;
	
	if (node->next != NULL) node->next = NULL;
	
	// Case 1: empty list
	if (head == NULL) return node;
	
	// Case 2: Node should be inserted at the front
	if (comparator(head->data, node->data) >= 0) {	// node is smaller than head

		node->next = head;
		return node;
	} 
	
	// Case 3: Node should be inserted in the middle or at the end
	Node *curr = head;
	
	// While a next node exists and the next node is smaller than the new node
	while (curr->next != NULL && comparator(curr->next->data, node->data) < 0) {
		
		curr = curr->next;
	}
	
	// Insert node inbetween two nodes or at the very end
	node->next = curr->next;
	curr->next = node;
	
	return head;
}
