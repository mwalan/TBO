#include <stdlib.h>
#include "queue.h"

typedef struct queue_node {
    BSTNode *data;
    struct queue_node *next;
} QueueNode;

struct queue {
    QueueNode *front;
    QueueNode *rear;
};

Queue* queue_create(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    if (q) q->front = q->rear = NULL;
    return q;
}

void queue_enqueue(Queue *q, BSTNode *node) {
    if (!q) return;
    QueueNode *new_node = (QueueNode*)malloc(sizeof(QueueNode));
    new_node->data = node;
    new_node->next = NULL;
    if (q->rear) q->rear->next = new_node;
    else q->front = new_node;
    q->rear = new_node;
}

BSTNode* queue_dequeue(Queue *q) {
    if (!q || !q->front) return NULL;
    QueueNode *temp = q->front;
    BSTNode *data = temp->data;
    q->front = temp->next;
    if (!q->front) q->rear = NULL;
    free(temp);
    return data;
}

int queue_is_empty(const Queue *q) {
    return !q || q->front == NULL;
}

void queue_destroy(Queue *q) {
    if (!q) return;
    while (!queue_is_empty(q)) queue_dequeue(q);
    free(q);
}