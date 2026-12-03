/*
 * Merge Sort Bottom-Up (Iterativo / Não-recursivo)
 * Referência: TBO - Aula 05 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo: O(N log N) em todos os casos (melhor, médio e pior).
 * Complexidade de Espaço: O(N) - Não é in-place.
 * Estável: Sim.
 */

#include <stdio.h>
#include <stdlib.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define SZ2 (sz + sz)
#define MIN(X, Y) ((X) < (Y) ? (X) : (Y))

static void merge(Item *a, Item *aux, int lo, int mid, int hi) {
    for (int k = lo; k <= hi; k++) {
        aux[k] = a[k];
    }
    int i = lo, j = mid + 1;
    for (int k = lo; k <= hi; k++) {
        if (i > mid)                    a[k] = aux[j++];
        else if (j > hi)                a[k] = aux[i++];
        else if (less(aux[j], aux[i]))  a[k] = aux[j++];
        else                            a[k] = aux[i++];
    }
}

void merge_sort_bottom_up(Item *a, int lo, int hi) {
    int n = (hi - lo) + 1;
    int y = hi;
    Item *aux = malloc((size_t)(hi + 1) * sizeof(Item));
    if (!aux) return;

    for (int sz = 1; sz < n; sz = SZ2) {
        for (int i = lo; i <= hi - sz; i += SZ2) {
            int x = i + SZ2 - 1;
            merge(a, aux, i, i + sz - 1, MIN(x, y));
        }
    }
    free(aux);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {38, 27, 43, 3, 9, 82, 10, 15, 22, 1, 7, 50};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    merge_sort_bottom_up(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
