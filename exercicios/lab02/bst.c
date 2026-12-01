#include <stdio.h>
#include <stdlib.h>
#include "bst.h"
#include "stack.h"
#include "queue.h"

struct node {
    int key;
    struct node *left;
    struct node *right;
};

struct bst {
    BSTNode *root;
};

int bst_node_key(BSTNode *n) {
    return n ? n->key : 0;
}

BST* bst_create(void) {
    BST *tree = (BST*)malloc(sizeof(BST));
    if (tree) tree->root = NULL;
    return tree;
}

static BSTNode* node_insert(BSTNode *node, int key) {
    if (!node) {
        BSTNode *new_node = (BSTNode*)malloc(sizeof(BSTNode));
        new_node->key = key;
        new_node->left = new_node->right = NULL;
        return new_node;
    }
    if (key < node->key) {
        node->left = node_insert(node->left, key);
    } else if (key > node->key) {
        node->right = node_insert(node->right, key);
    }
    return node;
}

void bst_insert(BST *tree, int key) {
    if (tree) tree->root = node_insert(tree->root, key);
}

static void node_destroy(BSTNode *node) {
    if (!node) return;
    node_destroy(node->left);
    node_destroy(node->right);
    free(node);
}

void bst_destroy(BST *tree) {
    if (!tree) return;
    node_destroy(tree->root);
    free(tree);
}

static int node_height(BSTNode *node) {
    if (!node) return -1;
    int h_left = node_height(node->left);
    int h_right = node_height(node->right);
    return 1 + (h_left > h_right ? h_left : h_right);
}

int bst_height(const BST *tree) {
    return tree ? node_height(tree->root) : -1;
}

/* --- Caminhamentos Recursivos --- */
static void rec_preorder_node(BSTNode *t, void (*visit)(BSTNode*)) {
    if (!t) return;
    visit(t);
    rec_preorder_node(t->left, visit);
    rec_preorder_node(t->right, visit);
}

void bst_rec_preorder(BST *t, void (*visit)(BSTNode*)) {
    if (t) rec_preorder_node(t->root, visit);
}

static void rec_inorder_node(BSTNode *t, void (*visit)(BSTNode*)) {
    if (!t) return;
    rec_inorder_node(t->left, visit);
    visit(t);
    rec_inorder_node(t->right, visit);
}

void bst_rec_inorder(BST *t, void (*visit)(BSTNode*)) {
    if (t) rec_inorder_node(t->root, visit);
}

static void rec_postorder_node(BSTNode *t, void (*visit)(BSTNode*)) {
    if (!t) return;
    rec_postorder_node(t->left, visit);
    rec_postorder_node(t->right, visit);
    visit(t);
}

void bst_rec_postorder(BST *t, void (*visit)(BSTNode*)) {
    if (t) rec_postorder_node(t->root, visit);
}

/* --- Caminhamentos Iterativos (Pilha) --- */
void bst_iter_preorder(BST *t, void (*visit)(BSTNode*)) {
    if (!t || !t->root) return;
    Stack *s = stack_create();
    stack_push(s, t->root);

    while (!stack_is_empty(s)) {
        BSTNode *curr = stack_pop(s);
        visit(curr);
        if (curr->right) stack_push(s, curr->right);
        if (curr->left) stack_push(s, curr->left);
    }
    stack_destroy(s);
}

void bst_iter_inorder(BST *t, void (*visit)(BSTNode*)) {
    if (!t || !t->root) return;
    Stack *s = stack_create();
    BSTNode *curr = t->root;

    while (curr != NULL || !stack_is_empty(s)) {
        while (curr != NULL) {
            stack_push(s, curr);
            curr = curr->left;
        }
        curr = stack_pop(s);
        visit(curr);
        curr = curr->right;
    }
    stack_destroy(s);
}

void bst_iter_postorder(BST *t, void (*visit)(BSTNode*)) {
    if (!t || !t->root) return;
    Stack *s1 = stack_create();
    Stack *s2 = stack_create();
    stack_push(s1, t->root);

    while (!stack_is_empty(s1)) {
        BSTNode *curr = stack_pop(s1);
        stack_push(s2, curr);
        if (curr->left) stack_push(s1, curr->left);
        if (curr->right) stack_push(s1, curr->right);
    }

    while (!stack_is_empty(s2)) {
        visit(stack_pop(s2));
    }
    stack_destroy(s1);
    stack_destroy(s2);
}

/* --- Caminhamento por Nível (Fila) --- */
void bst_level_order(BST *t, void (*visit)(BSTNode*)) {
    if (!t || !t->root) return;
    Queue *q = queue_create();
    queue_enqueue(q, t->root);

    while (!queue_is_empty(q)) {
        BSTNode *curr = queue_dequeue(q);
        visit(curr);
        if (curr->left) queue_enqueue(q, curr->left);
        if (curr->right) queue_enqueue(q, curr->right);
    }
    queue_destroy(q);
}