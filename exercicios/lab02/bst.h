#ifndef BST_H
#define BST_H

typedef struct node BSTNode;
typedef struct bst BST;

// Criação e destruição
BST* bst_create(void);
void bst_destroy(BST *tree);

// Operações básicas
void bst_insert(BST *tree, int key);
int bst_height(const BST *tree);

// Caminhamentos Recursivos (Exercício 3)
void bst_rec_preorder(BST *t, void (*visit)(BSTNode*));
void bst_rec_inorder(BST *t, void (*visit)(BSTNode*));
void bst_rec_postorder(BST *t, void (*visit)(BSTNode*));

// Caminhamentos Iterativos com Pilha (Exercício 5)
void bst_iter_preorder(BST *t, void (*visit)(BSTNode*));
void bst_iter_inorder(BST *t, void (*visit)(BSTNode*));
void bst_iter_postorder(BST *t, void (*visit)(BSTNode*));

// Caminhamento por Nível com Fila (Exercício 8)
void bst_level_order(BST *t, void (*visit)(BSTNode*));

// Getter para visitação
int bst_node_key(BSTNode *n);

#endif