/*
 * Árvore B (B-Tree - Generalização da Árvore 2-3 para blocos/páginas de disco)
 * Referência: TBO - Aula 11 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Permite até M - 1 chaves por nó (neste exemplo, M = 4 para visualização didática).
 * Complexidade de Tempo: O(log_M N) acessos a páginas (probes) / O(log N) em memória.
 * Complexidade de Espaço: O(N).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define M 4 // Ordem da árvore B (número máximo de filhos por nó; máx M-1 chaves)

typedef struct bnode {
    int n;                  // Número atual de chaves
    int keys[M - 1];        // Chaves ordenadas
    struct bnode *child[M]; // Ponteiros para filhos
    bool leaf;
} BNode;

static BNode *create_node(bool leaf) {
    BNode *node = calloc(1, sizeof(BNode));
    if (!node) return NULL;
    node->leaf = leaf;
    node->n = 0;
    return node;
}

bool btree_search(BNode *x, int key) {
    int i = 0;
    while (i < x->n && key > x->keys[i]) {
        i++;
    }
    if (i < x->n && key == x->keys[i]) {
        return true;
    }
    if (x->leaf) {
        return false;
    }
    return btree_search(x->child[i], key);
}

static void split_child(BNode *parent, int idx) {
    int t = M / 2;
    BNode *y = parent->child[idx];
    BNode *z = create_node(y->leaf);
    z->n = t - 1;

    for (int j = 0; j < t - 1; j++) {
        z->keys[j] = y->keys[j + t];
    }
    if (!y->leaf) {
        for (int j = 0; j < t; j++) {
            z->child[j] = y->child[j + t];
        }
    }
    y->n = t - 1;

    for (int j = parent->n; j >= idx + 1; j--) {
        parent->child[j + 1] = parent->child[j];
    }
    parent->child[idx + 1] = z;

    for (int j = parent->n - 1; j >= idx; j--) {
        parent->keys[j + 1] = parent->keys[j];
    }
    parent->keys[idx] = y->keys[t - 1];
    parent->n++;
}

static void insert_non_full(BNode *x, int key) {
    int i = x->n - 1;
    if (x->leaf) {
        while (i >= 0 && key < x->keys[i]) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = key;
        x->n++;
    } else {
        while (i >= 0 && key < x->keys[i]) {
            i--;
        }
        i++;
        if (x->child[i]->n == M - 1) {
            split_child(x, i);
            if (key > x->keys[i]) {
                i++;
            }
        }
        insert_non_full(x->child[i], key);
    }
}

BNode *btree_insert(BNode *root, int key) {
    if (root == NULL) {
        root = create_node(true);
        root->keys[0] = key;
        root->n = 1;
        return root;
    }
    if (root->n == M - 1) {
        BNode *s = create_node(false);
        s->child[0] = root;
        split_child(s, 0);
        int i = (s->keys[0] < key) ? 1 : 0;
        insert_non_full(s->child[i], key);
        return s;
    }
    insert_non_full(root, key);
    return root;
}

static void btree_traverse(BNode *x) {
    if (!x) return;
    int i;
    for (i = 0; i < x->n; i++) {
        if (!x->leaf) btree_traverse(x->child[i]);
        printf("%d ", x->keys[i]);
    }
    if (!x->leaf) btree_traverse(x->child[i]);
}

static void btree_free(BNode *x) {
    if (!x) return;
    if (!x->leaf) {
        for (int i = 0; i <= x->n; i++) {
            btree_free(x->child[i]);
        }
    }
    free(x);
}

int main(void) {
    BNode *root = NULL;
    int vals[] = {10, 20, 5, 6, 12, 30, 7, 17, 25, 3};
    int n = (int)(sizeof(vals) / sizeof(vals[0]));

    for (int i = 0; i < n; i++) {
        root = btree_insert(root, vals[i]);
    }

    printf("Chaves em ordem na B-Tree: ");
    btree_traverse(root);
    printf("\n");

    printf("Busca por 12: %s\n", btree_search(root, 12) ? "Encontrado" : "Nao encontrado");
    printf("Busca por 99: %s\n", btree_search(root, 99) ? "Encontrado" : "Nao encontrado");

    btree_free(root);
    return 0;
}
