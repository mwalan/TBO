#ifndef BST_H
#define BST_H

#include <stdbool.h>

typedef struct Node {
    int key;
    int size;             /* Quantidade de nós na subárvore enraizada aqui */
    struct Node *left;
    struct Node *right;
} Node;

typedef struct {
    Node *root;
} BST;

/* Ciclo de vida da árvore */
BST* bst_create(void);
void bst_destroy(BST *tree);

/* Consultas de propriedades */
int bst_size(const BST *tree);
int bst_height(const BST *tree);

/* Rotações fundamentais */
Node* rotate_right(Node *n);
Node* rotate_left(Node *n);

/* Modos de inserção */
void bst_insert_leaf(BST *tree, int key);       /* Ex 0: Inserção padrão nas folhas */
void bst_insert_root(BST *tree, int key);       /* Ex 1 e 2: Inserção na raiz com rotações */
void bst_insert_random(BST *tree, int key);     /* Ex 3: Inserção aleatória probabilística */

/* Particionamento e balanceamento */
void bst_partition(BST *tree, int k);          /* Ex 2: Coloca o k-ésimo menor elemento na raiz */
void bst_balance(BST *tree);                   /* Ex 2: Balanceamento perfeito recursivo */

/* Splay Tree */
bool bst_splay_search(BST *tree, int key);     /* Ex 4: Busca com operação de splay trazendo para a raiz */

#endif /* BST_H */