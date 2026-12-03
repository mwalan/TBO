/*
 * Dual-Pivot Quick Sort (Yaroslavskiy, 2009)
 * Referência: TBO - Aula 06 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Usa dois pivôs (p1 <= p2) para particionar em 3 sub-arrays (< p1, entre p1 e p2, > p2).
 * Amplamente usado para tipos primitivos (ex: Arrays.sort() no Java 7+).
 *
 * Complexidade de Tempo: O(N log N) médio / O(N^2) pior caso.
 * Complexidade de Espaço: O(log N) médio - In-place.
 * Estável: Não.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }

void dual_pivot_quick_sort(Item *a, int lo, int hi) {
    if (hi <= lo) return;

    if (less(a[hi], a[lo])) {
        exch(a[lo], a[hi]);
    }
    Item p1 = a[lo];
    Item p2 = a[hi];

    int lt = lo + 1;
    int gt = hi - 1;
    int i = lo + 1;

    while (i <= gt) {
        if (less(a[i], p1)) {
            exch(a[i], a[lt]);
            lt++;
            i++;
        } else if (less(p2, a[i])) {
            exch(a[i], a[gt]);
            gt--;
        } else {
            i++;
        }
    }
    lt--;
    gt++;
    exch(a[lo], a[lt]);
    exch(a[hi], a[gt]);

    dual_pivot_quick_sort(a, lo, lt - 1);
    if (less(p1, p2)) {
        dual_pivot_quick_sort(a, lt + 1, gt - 1);
    }
    dual_pivot_quick_sort(a, gt + 1, hi);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {24, 8, 42, 75, 29, 77, 38, 57, 12, 5, 42};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    dual_pivot_quick_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
