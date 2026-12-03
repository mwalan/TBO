/*
 * Insertion Sort (Ordenação por Inserção - versão otimizada com sentinela e deslocamento)
 * Referência: TBO - Aula 04 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo:
 *   - Melhor caso (array ordenado ou parcialmente ordenado): O(N)
 *   - Caso médio e pior caso (ordem inversa): O(N^2)
 * Complexidade de Espaço: O(1) - In-place.
 * Estável: Sim.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }
#define compexch(A, B) if (less(B, A)) exch(A, B)

void insertion_sort(Item *a, int lo, int hi) {
    if (hi <= lo) return;

    // Coloca o menor elemento em a[lo] para servir de sentinela
    for (int i = hi; i > lo; i--) {
        compexch(a[i - 1], a[i]);
    }

    // Desloca elementos maiores para a direita ao invés de fazer trocas completas
    for (int i = lo + 2; i <= hi; i++) {
        int j = i;
        Item v = a[i];
        while (less(v, a[j - 1])) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = v;
    }
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {29, 10, 14, 37, 13, 5, 42, 1};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    insertion_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
