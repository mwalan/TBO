/*
 * Busca Binária (Binary Search - Divisão e Conquista)
 * Referência: TBO - Aulas 02 e 03 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Requer que o array esteja previamente ordenado.
 * Complexidade de Tempo:
 *   - Melhor caso: O(1)
 *   - Caso médio e pior caso: O(log N)
 * Complexidade de Espaço: O(1) (versão iterativa).
 */

#include <stdio.h>

int bin_search(const int *a, int sz, int key) {
    int lo = 0, hi = sz - 1;
    while (lo <= hi) {
        int mid = lo + ((hi - lo) / 2); // Evita overflow de inteiros
        if (key < a[mid]) {
            hi = mid - 1;
        } else if (key > a[mid]) {
            lo = mid + 1;
        } else {
            return mid;
        }
    }
    return -1;
}

int main(void) {
    int a[] = {-40, -20, -10, 0, 5, 10, 30, 40};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    int chaves[] = {10, -40, 25};
    for (int i = 0; i < 3; i++) {
        int idx = bin_search(a, n, chaves[i]);
        if (idx != -1) {
            printf("Chave %d encontrada no indice %d.\n", chaves[i], idx);
        } else {
            printf("Chave %d nao encontrada.\n", chaves[i]);
        }
    }
    return 0;
}
