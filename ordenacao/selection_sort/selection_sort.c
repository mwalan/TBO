/*
 * Selection Sort (Ordenação por Seleção)
 * Referência: TBO - Aula 04 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo: O(N^2) em todos os casos (melhor, médio e pior).
 * Complexidade de Espaço: O(1) - In-place.
 * Estável: Não.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }

void selection_sort(Item *a, int lo, int hi) {
    for (int i = lo; i < hi; i++) {
        int min = i;
        for (int j = i + 1; j <= hi; j++) {
            if (less(a[j], a[min])) {
                min = j;
            }
        }
        exch(a[i], a[min]);
    }
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {64, 25, 12, 22, 11, 90, 34, 1};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    selection_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
