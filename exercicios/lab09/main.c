#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "bst.h"

#define DEFAULT_N 1000000
#define REPETICOES 10

/* Gera chaves pseudoaleatórias cobrindo um domínio de 32 bits positivo */
static inline int rand_key(void) {
    return (rand() << 15) ^ rand();
}

/* ------------------------------------------------------------
 * EXERCÍCIO 0: BST padrão com inserção em folhas
 * ------------------------------------------------------------ */
void main_ex0(void) {
    printf("=== EXERCICIO 0: BST Padrao (Insercao em Folhas) ===\n");
    int soma_alturas = 0;

    for (int rep = 0; rep < REPETICOES; rep++) {
        BST *tree = bst_create();
        for (int i = 0; i < DEFAULT_N; i++) {
            bst_insert_leaf(tree, rand_key());
        }
        int h = bst_height(tree);
        soma_alturas += h;
        printf("Repeticao %2d: Altura = %d\n", rep + 1, h);
        bst_destroy(tree);
    }

    double media = (double)soma_alturas / REPETICOES;
    printf("--------------------------------------------------\n");
    printf("Altura Media Obtida: %.2f\n", media);
    printf("Limite Inferior Teórico: floor(lg N) = %d\n", (int)floor(log2(DEFAULT_N)));
    printf("Limite Superior Esperado: ~4.311 * ln(N) = %.2f\n\n", 4.311 * log(DEFAULT_N));
}

/* ------------------------------------------------------------
 * EXERCÍCIO 1: Inserção na Raiz
 * ------------------------------------------------------------ */
void main_ex1(void) {
    printf("=== EXERCICIO 1: Insercao na Raiz com Rotacoes ===\n");
    int soma_alturas = 0;

    for (int rep = 0; rep < REPETICOES; rep++) {
        BST *tree = bst_create();
        for (int i = 0; i < DEFAULT_N; i++) {
            bst_insert_root(tree, rand_key());
        }
        int h = bst_height(tree);
        soma_alturas += h;
        printf("Repeticao %2d: Altura = %d\n", rep + 1, h);
        bst_destroy(tree);
    }

    double media = (double)soma_alturas / REPETICOES;
    printf("--------------------------------------------------\n");
    printf("Altura Media Obtida: %.2f\n", media);
    printf("(Nota: A distribuicao final de chaves aleatorias inseridas na raiz\n"
           "tem a mesma distribuicao estocastica do Exercício 0).\n\n");
}

/* ------------------------------------------------------------
 * EXERCÍCIO 2: Particionamento e Rebalanceamento Explícito
 * ------------------------------------------------------------ */
void main_ex2(void) {
    printf("=== EXERCICIO 2: Particionamento e Balanceamento ===\n");
    BST *tree = bst_create();

    printf("Inserindo %d chaves aleatórias na raiz...\n", DEFAULT_N);
    for (int i = 0; i < DEFAULT_N; i++) {
        bst_insert_root(tree, rand_key());
    }

    int h_antes = bst_height(tree);
    printf("Altura ANTES do balanceamento: %d\n", h_antes);

    printf("Executando bst_balance()...\n");
    bst_balance(tree);

    int h_depois = bst_height(tree);
    printf("Altura DEPOIS do balanceamento: %d\n", h_depois);
    printf("Altura minima teorica: floor(lg N) = %d\n\n", (int)floor(log2(DEFAULT_N)));

    bst_destroy(tree);
}

/* ------------------------------------------------------------
 * EXERCÍCIO 3: BST Aleatória (Randomized Insertion)
 * ------------------------------------------------------------ */
void main_ex3(void) {
    printf("=== EXERCICIO 3: Insercao Randomizada ===\n");

    /* Parte 1: Chaves Aleatórias */
    printf("-- Parte A: %d Chaves Aleatorias (10 repeticoes) --\n", DEFAULT_N);
    int soma_alturas_rand = 0;
    for (int rep = 0; rep < REPETICOES; rep++) {
        BST *tree = bst_create();
        for (int i = 0; i < DEFAULT_N; i++) {
            bst_insert_random(tree, rand_key());
        }
        int h = bst_height(tree);
        soma_alturas_rand += h;
        printf("Repeticao %2d: Altura = %d\n", rep + 1, h);
        bst_destroy(tree);
    }
    printf("Altura Media (Chaves Aleatorias): %.2f\n\n", (double)soma_alturas_rand / REPETICOES);

    /* Parte 2: Chaves Ordenadas (0 a N-1) */
    printf("-- Parte B: Sequencia Ordenada 0..%d (10 repeticoes) --\n", DEFAULT_N - 1);
    int soma_alturas_ord = 0;
    for (int rep = 0; rep < REPETICOES; rep++) {
        BST *tree = bst_create();
        for (int i = 0; i < DEFAULT_N; i++) {
            bst_insert_random(tree, i);
        }
        int h = bst_height(tree);
        soma_alturas_ord += h;
        printf("Repeticao %2d: Altura = %d\n", rep + 1, h);
        bst_destroy(tree);
    }
    printf("Altura Media (Chaves Ordenadas): %.2f\n", (double)soma_alturas_ord / REPETICOES);
    printf("(Nota: A insercao randomizada previne a degeneracao da arvore mesmo com entrada ordenada).\n\n");
}

/* ------------------------------------------------------------
 * EXERCÍCIO 4: Splay Trees (Extra)
 * ------------------------------------------------------------ */
void main_ex4(void) {
    printf("=== EXERCICIO 4: Splay Tree (Efeito das Buscas na Altura) ===\n");
    int N_splay = 10000;
    BST *tree = bst_create();

    printf("Inserindo sequencia ordenada de 0 a %d via insercao comum...\n", N_splay - 1);
    for (int i = 0; i < N_splay; i++) {
        bst_insert_leaf(tree, i);
    }

    printf("Altura inicial degenerada: %d\n", bst_height(tree));
    printf("Executando buscas de 0 a 9 com splaying:\n");

    for (int k = 0; k < 10; k++) {
        bst_splay_search(tree, k);
        printf("Apos buscar %d -> Nova Altura: %d (Raiz: %d)\n", k, bst_height(tree), tree->root->key);
    }

    bst_destroy(tree);
    printf("\n");
}

/* ------------------------------------------------------------
 * PONTO DE ENTRADA
 * Comente ou descomente as chamadas abaixo conforme o teste desejado.
 * ------------------------------------------------------------ */
int main(void) {
    srand((unsigned int)time(NULL));

    /* Descomente apenas o exercicio que deseja executar no momento: */
    main_ex0();
    main_ex1();
    main_ex2();
    main_ex3();
    main_ex4();

    return 0;
}