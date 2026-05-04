#ifndef SORT_LINKED_LIST_H
#define SORT_LINKED_LIST_H

int compareStringsCustom(void *a, void *b);

Node *mergeSort(Node *head, int (*comparator)(void *, void *));

Node *insertNode(Node *head, Node *node, int (*comparator)(void *, void *));

#endif
