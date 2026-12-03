/*
 * Árvore Binária de Busca (BST - Binary Search Tree)
 * Referência: TBO - Aula 10 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Implementa get, put, min, floor, rank, traverse (in-order), delmin e Hibbard deletion.
 * Complexidade de Tempo:
 *   - Caso médio (inserção aleatória): O(log N) para busca e inserção; O(sqrt(N)) após muitas remoções (Hibbard)
 *   - Pior caso (árvore degenerada): O(N)
 * Complexidade de Espaço: O(N).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char Key;
typedef int Value;
#define NULL_Key '\0'
#define NULL_Value (-1)

typedef struct node Node;
struct node {
    Key key;
    Value val;
    Node *l, *r;
    int size;
};

static Node *root = NULL;

static int compare(Key a, Key b) {
    return (a > b) - (a < b);
}

static int node_size(Node *n) {
    return (n == NULL) ? 0 : n->size;
}

static Node *create_node(Key key, Value val, int sz) {
    Node *n = malloc(sizeof(Node));
    if (!n) return NULL;
    n->key = key;
    n->val = val;
    n->l = n->r = NULL;
    n->size = sz;
    return n;
}

Value ST_get(Key key) {
    Node *n = root;
    while (n != NULL) {
        int cmp = compare(key, n->key);
        if (cmp < 0)      n = n->l;
        else if (cmp > 0) n = n->r;
        else              return n->val;
    }
    return NULL_Value;
}

static Node *rec_put(Node *n, Key key, Value val) {
    if (n == NULL) return create_node(key, val, 1);
    int cmp = compare(key, n->key);
    if (cmp < 0)      n->l = rec_put(n->l, key, val);
    else if (cmp > 0) n->r = rec_put(n->r, key, val);
    else              n->val = val;
    n->size = node_size(n->l) + node_size(n->r) + 1;
    return n;
}

void ST_put(Key key, Value val) {
    root = rec_put(root, key, val);
}

static Node *rec_min(Node *n) {
    if (n == NULL || n->l == NULL) return n;
    return rec_min(n->l);
}

static Node *rec_floor(Node *n, Key key) {
    if (n == NULL) return NULL;
    int cmp = compare(key, n->key);
    if (cmp == 0) return n;
    if (cmp < 0)  return rec_floor(n->l, key);
    Node *t = rec_floor(n->r, key);
    return (t != NULL) ? t : n;
}

Key ST_floor(Key key) {
    Node *n = rec_floor(root, key);
    return (n == NULL) ? NULL_Key : n->key;
}

static int rec_rank(Node *n, Key key) {
    if (n == NULL) return 0;
    int cmp = compare(key, n->key);
    if (cmp < 0)      return rec_rank(n->l, key);
    else if (cmp > 0) return 1 + node_size(n->l) + rec_rank(n->r, key);
    else              return node_size(n->l);
}

int ST_rank(Key key) {
    return rec_rank(root, key);
}

static Node *rec_delmin(Node *n, bool del) {
    if (n->l == NULL) {
        Node *r = n->r;
        if (del) free(n);
        return r;
    }
    n->l = rec_delmin(n->l, del);
    n->size = node_size(n->l) + node_size(n->r) + 1;
    return n;
}

static Node *rec_delete(Node *n, Key key) {
    if (n == NULL) return NULL;
    int cmp = compare(key, n->key);
    if (cmp < 0) {
        n->l = rec_delete(n->l, key);
    } else if (cmp > 0) {
        n->r = rec_delete(n->r, key);
    } else {
        if (n->r == NULL) { Node *l = n->l; free(n); return l; }
        if (n->l == NULL) { Node *r = n->r; free(n); return r; }
        Node *t = n;
        n = rec_min(t->r);
        n->r = rec_delmin(t->r, false);
        n->l = t->l;
        free(t);
    }
    n->size = node_size(n->l) + node_size(n->r) + 1;
    return n;
}

void ST_delete(Key key) {
    root = rec_delete(root, key);
}

static void rec_traverse(Node *n) {
    if (n == NULL) return;
    rec_traverse(n->l);
    printf("(%c:%d) ", n->key, n->val);
    rec_traverse(n->r);
}

static void rec_free(Node *n) {
    if (n == NULL) return;
    rec_free(n->l);
    rec_free(n->r);
    free(n);
}

int main(void) {
    const char *input = "SEARCHEXAMPLE";
    for (int i = 0; input[i] != '\0'; i++) {
        ST_put(input[i], i);
    }

    printf("In-order: ");
    rec_traverse(root);
    printf("\n");

    printf("get('H') = %d, floor('G') = %c, rank('R') = %d\n",
           ST_get('H'), ST_floor('G'), ST_rank('R'));

    ST_delete('E');
    printf("Apos delete('E'): ");
    rec_traverse(root);
    printf("\n");

    rec_free(root);
    return 0;
}
