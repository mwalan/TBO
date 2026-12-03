/*
 * Tabela Hash com Separate Chaining (Encadeamento Separado)
 * Referência: TBO - Aula 12 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Usa método de Horner com base prima (251) e listas encadeadas para colisões.
 * Complexidade de Tempo:
 *   - Caso médio (hashing uniforme, fator de carga constante): O(1) para busca, inserção e remoção
 *   - Pior caso (todas as chaves no mesmo bucket): O(N)
 * Complexidade de Espaço: O(N + M).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NULL_Value (-1)

typedef struct node {
    char *key;
    int val;
    struct node *next;
} Node;

typedef struct {
    Node **st;
    int M; // Número de buckets
    int N; // Número de chaves
} HashSC;

static uint32_t horner_hash(const char *s, int M) {
    uint32_t h = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        h = (251 * h + (unsigned char)s[i]) % (uint32_t)M;
    }
    return h;
}

HashSC *hash_create(int M) {
    HashSC *ht = malloc(sizeof(HashSC));
    if (!ht) return NULL;
    ht->M = M;
    ht->N = 0;
    ht->st = calloc((size_t)M, sizeof(Node *));
    return ht;
}

int hash_get(HashSC *ht, const char *key) {
    uint32_t i = horner_hash(key, ht->M);
    for (Node *x = ht->st[i]; x != NULL; x = x->next) {
        if (strcmp(x->key, key) == 0) return x->val;
    }
    return NULL_Value;
}

void hash_put(HashSC *ht, const char *key, int val) {
    uint32_t i = horner_hash(key, ht->M);
    for (Node *x = ht->st[i]; x != NULL; x = x->next) {
        if (strcmp(x->key, key) == 0) {
            x->val = val;
            return;
        }
    }
    Node *n = malloc(sizeof(Node));
    if (!n) return;
    n->key = malloc(strlen(key) + 1);
    strcpy(n->key, key);
    n->val = val;
    n->next = ht->st[i];
    ht->st[i] = n;
    ht->N++;
}

void hash_delete(HashSC *ht, const char *key) {
    uint32_t i = horner_hash(key, ht->M);
    Node *prev = NULL, *curr = ht->st[i];
    while (curr != NULL) {
        if (strcmp(curr->key, key) == 0) {
            if (prev == NULL) ht->st[i] = curr->next;
            else prev->next = curr->next;
            free(curr->key);
            free(curr);
            ht->N--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void hash_free(HashSC *ht) {
    for (int i = 0; i < ht->M; i++) {
        Node *curr = ht->st[i];
        while (curr != NULL) {
            Node *tmp = curr;
            curr = curr->next;
            free(tmp->key);
            free(tmp);
        }
    }
    free(ht->st);
    free(ht);
}

int main(void) {
    HashSC *ht = hash_create(17);
    const char *palavras[] = {"ufes", "tbo", "algoritmo", "hash", "busca", "ordenacao"};
    int n = (int)(sizeof(palavras) / sizeof(palavras[0]));

    for (int i = 0; i < n; i++) {
        hash_put(ht, palavras[i], (i + 1) * 10);
    }

    printf("hash_get(\"tbo\") = %d\n", hash_get(ht, "tbo"));
    printf("hash_get(\"hash\") = %d\n", hash_get(ht, "hash"));
    printf("hash_get(\"inexistente\") = %d\n", hash_get(ht, "inexistente"));

    hash_delete(ht, "hash");
    printf("hash_get(\"hash\") apos delete = %d\n", hash_get(ht, "hash"));

    hash_free(ht);
    return 0;
}
