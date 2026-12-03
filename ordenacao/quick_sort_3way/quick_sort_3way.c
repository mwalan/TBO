/*
 * 3-Way Quick Sort (Particionamento de Dijkstra / Problema da Bandeira Holandesa)
 * Referência: TBO - Aula 06 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Ideal para arrays com muitas chaves duplicadas.
 * Complexidade de Tempo:
 *   - Melhor caso (número constante de chaves distintas): O(N)
 *   - Caso médio: O(N log N)
 *   - Pior caso: O(N^2)
 * Complexidade de Espaço: O(log N) médio - In-place.
 * Estável: Não.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }

void quick_sort_3way(Item *a, int lo, int hi) {
    if (hi <= lo) return;

    Item v = a[lo];
    int lt = lo, gt = hi, i = lo;

    while (i <= gt) {
        if (less(a[i], v)) {
            exch(a[lt], a[i]);
            lt++;
            i++;
        } else if (less(v, a[i])) {
            exch(a[i], a[gt]);
            gt--;
        } else {
            i++;
        }
    }
    // a[lo..lt-1] < v == a[lt..gt] < a[gt+1..hi]
    quick_sort_3way(a, lo, lt - 1);
    quick_sort_3way(a, gt + 1, hi);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {3, 1, 2, 3, 2, 1, 3, 2, 1, 2, 3, 1};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    quick_sort_3way(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
