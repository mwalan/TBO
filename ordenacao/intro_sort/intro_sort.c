/*
 * Intro Sort (Introsort: Quick Sort + Heap Sort + Insertion Sort)
 * Referência: TBO - Aula 07 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Executa Quick Sort, faz fallback para Heap Sort se a profundidade exceder 2*lg(N)
 * e usa Insertion Sort para sub-arrays pequenos (<= 16). Usado na C++ STL e .NET.
 *
 * Complexidade de Tempo: O(N log N) garantido no pior caso.
 * Complexidade de Espaço: O(log N) - In-place.
 * Estável: Não.
 */

#include <stdio.h>
#include <math.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }
#define CUTOFF 16

static void insert_sort(Item *a, int lo, int hi) {
    for (int i = lo + 1; i <= hi; i++) {
        Item v = a[i];
        int j = i;
        while (j > lo && less(v, a[j - 1])) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = v;
    }
}

static void fix_down(Item *pq, int sz, int k) {
    while (2 * k <= sz) {
        int j = 2 * k;
        if (j < sz && less(pq[j], pq[j + 1])) j++;
        if (!less(pq[k], pq[j])) break;
        exch(pq[k], pq[j]);
        k = j;
    }
}

static void heap_sort_range(Item *a, int lo, int hi) {
    int n = hi - lo + 1;
    Item *pq = a + lo - 1;
    for (int k = n / 2; k >= 1; k--) fix_down(pq, n, k);
    while (n > 1) {
        exch(pq[1], pq[n]);
        fix_down(pq, --n, 1);
    }
}

static int partition(Item *a, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    if (less(a[mid], a[lo])) exch(a[lo], a[mid]);
    if (less(a[hi], a[lo]))  exch(a[lo], a[hi]);
    if (less(a[hi], a[mid])) exch(a[mid], a[hi]);
    exch(a[lo], a[mid]);

    int i = lo, j = hi + 1;
    Item v = a[lo];
    while (1) {
        while (less(a[++i], v)) if (i == hi) break;
        while (less(v, a[--j])) if (j == lo) break;
        if (i >= j) break;
        exch(a[i], a[j]);
    }
    exch(a[lo], a[j]);
    return j;
}

static void introsort_rec(Item *a, int lo, int hi, int depth_limit) {
    int size = hi - lo + 1;
    if (size <= CUTOFF) {
        insert_sort(a, lo, hi);
        return;
    }
    if (depth_limit == 0) {
        heap_sort_range(a, lo, hi);
        return;
    }
    int j = partition(a, lo, hi);
    introsort_rec(a, lo, j - 1, depth_limit - 1);
    introsort_rec(a, j + 1, hi, depth_limit - 1);
}

void intro_sort(Item *a, int lo, int hi) {
    int n = hi - lo + 1;
    if (n <= 1) return;
    int depth_limit = 2 * (int)log2((double)n);
    introsort_rec(a, lo, hi, depth_limit);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {45, 12, 88, 3, 19, 72, 5, 31, 64, 9, 27, 50, 1, 99, 14, 22, 38, 6, 81, 17};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    intro_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
