#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

Node* createNode(void *data, int size);

void destroyList(Node *head);

void destroyNode(Node *node);

Node* popHead(Node **headReference);

void printList(Node *head, void (*fptr)(void *));

void printStrings(void *s);

#endif
