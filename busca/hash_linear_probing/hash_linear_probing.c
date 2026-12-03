/*
 * Tabela Hash com Linear Probing (Endereçamento Aberto / Sondagem Linear)
 * Referência: TBO - Aula 12 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Mantém taxa de ocupação N/M <= 1/2 via redimensionamento (rehash).
 * Remoção faz rehash das chaves subsequentes no mesmo cluster.
 *
 * Complexidade de Tempo:
 *   - Caso médio (hashing uniforme, N/M <= 1/2): O(1) para busca, inserção e remoção
 *   - Pior caso: O(N)
 * Complexidade de Espaço: O(M) (tipicamente M ~ 2N).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NULL_Value (-1)

typedef struct {
    char **keys;
    int *vals;
    int M;
    int N;
} HashLP;

static uint32_t horner_hash(const char *s, int M) {
    uint32_t h = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        h = (251 * h + (unsigned char)s[i]) % (uint32_t)M;
    }
    return h;
}

HashLP *hash_create(int M) {
    HashLP *ht = malloc(sizeof(HashLP));
    if (!ht) return NULL;
    ht->M = M;
    ht->N = 0;
    ht->keys = calloc((size_t)M, sizeof(char *));
    ht->vals = calloc((size_t)M, sizeof(int));
    return ht;
}

void hash_put(HashLP *ht, const char *key, int val);

static void hash_resize(HashLP *ht, int new_M) {
    HashLP *temp = hash_create(new_M);
    for (int i = 0; i < ht->M; i++) {
        if (ht->keys[i] != NULL) {
            hash_put(temp, ht->keys[i], ht->vals[i]);
            free(ht->keys[i]);
        }
    }
    free(ht->keys);
    free(ht->vals);
    ht->keys = temp->keys;
    ht->vals = temp->vals;
    ht->M = temp->M;
    ht->N = temp->N;
    free(temp);
}

void hash_put(HashLP *ht, const char *key, int val) {
    if (ht->N >= ht->M / 2) {
        hash_resize(ht, 2 * ht->M);
    }
    uint32_t i = horner_hash(key, ht->M);
    while (ht->keys[i] != NULL) {
        if (strcmp(ht->keys[i], key) == 0) {
            ht->vals[i] = val;
            return;
        }
        i = (i + 1) % (uint32_t)ht->M;
    }
    ht->keys[i] = malloc(strlen(key) + 1);
    strcpy(ht->keys[i], key);
    ht->vals[i] = val;
    ht->N++;
}

int hash_get(HashLP *ht, const char *key) {
    uint32_t i = horner_hash(key, ht->M);
    while (ht->keys[i] != NULL) {
        if (strcmp(ht->keys[i], key) == 0) {
            return ht->vals[i];
        }
        i = (i + 1) % (uint32_t)ht->M;
    }
    return NULL_Value;
}

void hash_delete(HashLP *ht, const char *key) {
    uint32_t i = horner_hash(key, ht->M);
    while (ht->keys[i] != NULL && strcmp(ht->keys[i], key) != 0) {
        i = (i + 1) % (uint32_t)ht->M;
    }
    if (ht->keys[i] == NULL) return; // Não encontrada

    free(ht->keys[i]);
    ht->keys[i] = NULL;
    ht->N--;

    // Rehash de todas as chaves à direita no mesmo cluster
    i = (i + 1) % (uint32_t)ht->M;
    while (ht->keys[i] != NULL) {
        char *k_rehash = ht->keys[i];
        int v_rehash = ht->vals[i];
        ht->keys[i] = NULL;
        ht->N--;
        hash_put(ht, k_rehash, v_rehash);
        free(k_rehash);
        i = (i + 1) % (uint32_t)ht->M;
    }

    if (ht->N > 0 && ht->N <= ht->M / 8 && ht->M > 16) {
        hash_resize(ht, ht->M / 2);
    }
}

void hash_free(HashLP *ht) {
    for (int i = 0; i < ht->M; i++) {
        free(ht->keys[i]);
    }
    free(ht->keys);
    free(ht->vals);
    free(ht);
}

int main(void) {
    HashLP *ht = hash_create(16);
    const char *palavras[] = {"ufes", "tbo", "algoritmo", "hash", "busca", "ordenacao", "linear"};
    int n = (int)(sizeof(palavras) / sizeof(palavras[0]));

    for (int i = 0; i < n; i++) {
        hash_put(ht, palavras[i], (i + 1) * 100);
    }

    printf("hash_get(\"linear\") = %d\n", hash_get(ht, "linear"));
    printf("hash_get(\"tbo\") = %d\n", hash_get(ht, "tbo"));

    hash_delete(ht, "tbo");
    printf("hash_get(\"tbo\") apos delete = %d\n", hash_get(ht, "tbo"));
    printf("hash_get(\"linear\") apos delete de tbo = %d\n", hash_get(ht, "linear"));

    hash_free(ht);
    return 0;
}
