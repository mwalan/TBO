/*
 * Árvore Rubro-Negra Inclinada à Esquerda (LLRB - Left-Leaning Red-Black BST)
 * Referência: TBO - Aula 11 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Representa uma árvore 2-3 balanceada usando arcos vermelhos inclinados à esquerda.
 * Complexidade de Tempo: O(log N) garantido no pior caso para busca, inserção e remoção (altura <= 2 lg N).
 * Complexidade de Espaço: O(N).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED   true
#define BLACK false

typedef char Key;
typedef int Value;
#define NULL_Value (-1)

typedef struct node RBT;
struct node {
    Key key;
    Value val;
    bool color;
    RBT *l, *r;
};

static int compare(Key a, Key b) {
    return (a > b) - (a < b);
}

static bool is_red(RBT *x) {
    if (x == NULL) return BLACK;
    return x->color;
}

static RBT *create_node(Key key, Value val, bool color) {
    RBT *n = malloc(sizeof(RBT));
    if (!n) return NULL;
    n->key = key;
    n->val = val;
    n->color = color;
    n->l = n->r = NULL;
    return n;
}

static RBT *rotate_left(RBT *h) {
    RBT *x = h->r;
    h->r = x->l;
    x->l = h;
    x->color = x->l->color;
    x->l->color = RED;
    return x;
}

static RBT *rotate_right(RBT *h) {
    RBT *x = h->l;
    h->l = x->r;
    x->r = h;
    x->color = x->r->color;
    x->r->color = RED;
    return x;
}

static void flip_colors(RBT *h) {
    h->color = RED;
    h->l->color = BLACK;
    h->r->color = BLACK;
}

RBT *RBT_insert(RBT *h, Key key, Value val) {
    if (h == NULL) return create_node(key, val, RED);

    int cmp = compare(key, h->key);
    if (cmp < 0)      h->l = RBT_insert(h->l, key, val);
    else if (cmp > 0) h->r = RBT_insert(h->r, key, val);
    else              h->val = val;

    // Inclina arco vermelho à direita para a esquerda
    if (is_red(h->r) && !is_red(h->l))      h = rotate_left(h);
    // Balanceia 4-node temporário (dois vermelhos seguidos à esquerda)
    if (is_red(h->l) && is_red(h->l->l))    h = rotate_right(h);
    // Divide 4-node (dois filhos vermelhos)
    if (is_red(h->l) && is_red(h->r))       flip_colors(h);

    return h;
}

Value RBT_search(RBT *n, Key key) {
    while (n != NULL) {
        int cmp = compare(key, n->key);
        if (cmp < 0)      n = n->l;
        else if (cmp > 0) n = n->r;
        else              return n->val;
    }
    return NULL_Value;
}

static void RBT_traverse(RBT *n) {
    if (n == NULL) return;
    RBT_traverse(n->l);
    printf("(%c:%d,%c) ", n->key, n->val, n->color == RED ? 'R' : 'B');
    RBT_traverse(n->r);
}

static void RBT_free(RBT *n) {
    if (n == NULL) return;
    RBT_free(n->l);
    RBT_free(n->r);
    free(n);
}

int main(void) {
    RBT *root = NULL;
    const char *input = "SEARCHEXAMPLE";
    for (int i = 0; input[i] != '\0'; i++) {
        root = RBT_insert(root, input[i], i);
        root->color = BLACK; // Raiz é sempre preta
    }

    printf("LLRB In-order (chave:valor,cor):\n  ");
    RBT_traverse(root);
    printf("\n");

    printf("Busca por 'M': %d\n", RBT_search(root, 'M'));
    printf("Busca por 'Z': %d\n", RBT_search(root, 'Z'));

    RBT_free(root);
    return 0;
}
