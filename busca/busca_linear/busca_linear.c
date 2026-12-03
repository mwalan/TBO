/*
 * Busca Linear (Busca Sequencial - Força Bruta)
 * Referência: TBO - Aula 03 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo:
 *   - Melhor caso: O(1)
 *   - Caso médio e pior caso: O(N)
 * Complexidade de Espaço: O(1).
 */

#include <stdio.h>

int busca_linear(const int *a, int n, int key) {
    for (int i = 0; i < n; i++) {
        if (a[i] == key) {
            return i;
        }
    }
    return -1;
}

int main(void) {
    int a[] = {30, -40, -20, -10, 40, 0, 10, 5};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    int key = 10;

    int idx = busca_linear(a, n, key);
    if (idx != -1) {
        printf("Chave %d encontrada no indice %d.\n", key, idx);
    } else {
        printf("Chave %d nao encontrada.\n", key);
    }
    return 0;
}
