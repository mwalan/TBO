#include <stdio.h>
#include "bst.h"
// ALTERAR PARA %d CASO QUEIRA TESTAR COM NUMEROS INTEIROS
void print_node(BSTNode *node) {
    printf("%c ", (char)bst_node_key(node));
}

int main(void) {
    BST *t = bst_create();

    // CASO DE TESTE
    char sequence[] = {'F', 'B', 'G', 'A', 'D', 'I', 'C', 'E', 'H', 'Z', 'V', 'K'};
    int n = sizeof(sequence) / sizeof(sequence[0]);

    for (int i = 0; i < n; i++) {
        bst_insert(t, (int)sequence[i]);
    }

    printf("Altura da BST: %d\n\n", bst_height(t));

    printf("Rec Pre-order:    "); bst_rec_preorder(t, print_node);   printf("\n");
    printf("Iter Pre-order:   "); bst_iter_preorder(t, print_node);  printf("\n\n");

    printf("Rec In-order:     "); bst_rec_inorder(t, print_node);    printf("\n");
    printf("Iter In-order:    "); bst_iter_inorder(t, print_node);   printf("\n\n");

    printf("Rec Post-order:   "); bst_rec_postorder(t, print_node);  printf("\n");
    printf("Iter Post-order:  "); bst_iter_postorder(t, print_node); printf("\n\n");

    printf("Level-order:      "); bst_level_order(t, print_node);    printf("\n");

    bst_destroy(t);
    return 0;
}