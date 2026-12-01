#ifndef QUEUE_H
#define QUEUE_H

#include "bst.h"

typedef struct queue Queue;

Queue* queue_create(void);
void queue_destroy(Queue *q);
void queue_enqueue(Queue *q, BSTNode *node);
BSTNode* queue_dequeue(Queue *q);
int queue_is_empty(const Queue *q);

#endif