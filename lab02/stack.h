#ifndef STACK_H
#define STACK_H

#include "bst.h"

typedef struct stack Stack;

Stack* stack_create(void);
void stack_destroy(Stack *s);
void stack_push(Stack *s, BSTNode *node);
BSTNode* stack_pop(Stack *s);
int stack_is_empty(const Stack *s);

#endif