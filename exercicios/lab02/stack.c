#include <stdlib.h>
#include "stack.h"

typedef struct stack_node {
    BSTNode *data;
    struct stack_node *next;
} StackNode;

struct stack {
    StackNode *top;
};

Stack* stack_create(void) {
    Stack *s = (Stack*)malloc(sizeof(Stack));
    if (s) s->top = NULL;
    return s;
}

void stack_push(Stack *s, BSTNode *node) {
    if (!s) return;
    StackNode *new_node = (StackNode*)malloc(sizeof(StackNode));
    new_node->data = node;
    new_node->next = s->top;
    s->top = new_node;
}

BSTNode* stack_pop(Stack *s) {
    if (!s || !s->top) return NULL;
    StackNode *temp = s->top;
    BSTNode *data = temp->data;
    s->top = temp->next;
    free(temp);
    return data;
}

int stack_is_empty(const Stack *s) {
    return !s || s->top == NULL;
}

void stack_destroy(Stack *s) {
    if (!s) return;
    while (!stack_is_empty(s)) stack_pop(s);
    free(s);
}