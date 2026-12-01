#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

/* --- Funções utilitárias internas --- */

static int node_size(Node *n) {
    return (n == NULL) ? 0 : n->size;
}

static void update_size(Node *n) {
    if (n != NULL) {
        n->size = 1 + node_size(n->left) + node_size(n->right);
    }
}

static Node* create_node(int key) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) {
        perror("Erro de alocação de memória");
        exit(EXIT_FAILURE);
    }
    n->key = key;
    n->size = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

static void destroy_nodes(Node *n) {
    if (n == NULL) return;
    destroy_nodes(n->left);
    destroy_nodes(n->right);
    free(n);
}

static int height_recursive(Node *n) {
    if (n == NULL) return -1;
    int hl = height_recursive(n->left);
    int hr = height_recursive(n->right);
    return 1 + (hl > hr ? hl : hr);
}

/* --- Ciclo de vida e consultas --- */

BST* bst_create(void) {
    BST *tree = (BST*)malloc(sizeof(BST));
    if (!tree) {
        perror("Erro de alocação de memória");
        exit(EXIT_FAILURE);
    }
    tree->root = NULL;
    return tree;
}

void bst_destroy(BST *tree) {
    if (tree == NULL) return;
    destroy_nodes(tree->root);
    free(tree);
}

int bst_size(const BST *tree) {
    if (tree == NULL) return 0;
    return node_size(tree->root);
}

int bst_height(const BST *tree) {
    if (tree == NULL) return -1;
    return height_recursive(tree->root);
}

/* --- Rotações --- */

Node* rotate_right(Node *n) {
    if (n == NULL || n->left == NULL) return n;
    Node *t = n->left;
    n->left = t->right;
    t->right = n;
    
    update_size(n);
    update_size(t);
    return t;
}

Node* rotate_left(Node *n) {
    if (n == NULL || n->right == NULL) return n;
    Node *t = n->right;
    n->right = t->left;
    t->left = n;
    
    update_size(n);
    update_size(t);
    return t;
}

/* --- Ex 0: Inserção Padrão (Folhas) --- */

static Node* insert_leaf_rec(Node *n, int key) {
    if (n == NULL) return create_node(key);
    if (key < n->key) {
        n->left = insert_leaf_rec(n->left, key);
    } else if (key > n->key) {
        n->right = insert_leaf_rec(n->right, key);
    }
    update_size(n);
    return n;
}

void bst_insert_leaf(BST *tree, int key) {
    if (tree == NULL) return;
    tree->root = insert_leaf_rec(tree->root, key);
}

/* --- Ex 1: Inserção na Raiz --- */

static Node* insert_root_rec(Node *n, int key) {
    if (n == NULL) return create_node(key);
    if (key < n->key) {
        n->left = insert_root_rec(n->left, key);
        n = rotate_right(n);
    } else if (key > n->key) {
        n->right = insert_root_rec(n->right, key);
        n = rotate_left(n);
    }
    update_size(n);
    return n;
}

void bst_insert_root(BST *tree, int key) {
    if (tree == NULL) return;
    tree->root = insert_root_rec(tree->root, key);
}

/* --- Ex 2: Particionamento e Balanceamento --- */

static Node* partition_rec(Node *n, int k) {
    if (n == NULL) return NULL;
    int t = node_size(n->left);
    if (t > k) {
        n->left = partition_rec(n->left, k);
        n = rotate_right(n);
    } else if (t < k) {
        n->right = partition_rec(n->right, k - t - 1);
        n = rotate_left(n);
    }
    update_size(n);
    return n;
}

void bst_partition(BST *tree, int k) {
    if (tree == NULL || tree->root == NULL) return;
    if (k < 0 || k >= node_size(tree->root)) return;
    tree->root = partition_rec(tree->root, k);
}

static Node* balance_rec(Node *n) {
    if (node_size(n) < 2) return n;
    n = partition_rec(n, node_size(n) / 2);
    n->left = balance_rec(n->left);
    n->right = balance_rec(n->right);
    update_size(n);
    return n;
}

void bst_balance(BST *tree) {
    if (tree == NULL || tree->root == NULL) return;
    tree->root = balance_rec(tree->root);
}

/* --- Ex 3: Inserção Aleatória (Randomized BST) --- */

static Node* insert_random_rec(Node *n, int key) {
    if (n == NULL) return create_node(key);
    
    /* Probabilidade 1 / (tamanho(n) + 1) de inserir na raiz */
    if (rand() % (node_size(n) + 1) == 0) {
        return insert_root_rec(n, key);
    }
    
    if (key < n->key) {
        n->left = insert_random_rec(n->left, key);
    } else if (key > n->key) {
        n->right = insert_random_rec(n->right, key);
    }
    update_size(n);
    return n;
}

void bst_insert_random(BST *tree, int key) {
    if (tree == NULL) return;
    tree->root = insert_random_rec(tree->root, key);
}

/* --- Ex 4: Splay Tree --- */

static Node* splay_rec(Node *root, int key) {
    if (root == NULL) return NULL;

    if (key < root->key) {
        if (root->left == NULL) return root;

        if (key < root->left->key) { /* Zig-Zig (\) */
            root->left->left = splay_rec(root->left->left, key);
            root = rotate_right(root);
        } else if (key > root->left->key) { /* Zig-Zag (/) */
            root->left->right = splay_rec(root->left->right, key);
            if (root->left->right != NULL)
                root->left = rotate_left(root->left);
        }

        return (root->left == NULL) ? root : rotate_right(root);
    } else if (key > root->key) {
        if (root->right == NULL) return root;

        if (key < root->right->key) { /* Zag-Zig (\) */
            root->right->left = splay_rec(root->right->left, key);
            if (root->right->left != NULL)
                root->right = rotate_right(root->right);
        } else if (key > root->right->key) { /* Zag-Zag (/) */
            root->right->right = splay_rec(root->right->right, key);
            root = rotate_left(root);
        }

        return (root->right == NULL) ? root : rotate_left(root);
    }

    return root; /* Chave encontrada na raiz */
}

bool bst_splay_search(BST *tree, int key) {
    if (tree == NULL || tree->root == NULL) return false;
    tree->root = splay_rec(tree->root, key);
    return (tree->root->key == key);
}