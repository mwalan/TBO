/*
 * Quick Sort Clássico (com Shuffle, Mediana de 3 e Cutoff para Insertion Sort)
 * Referência: TBO - Aula 06 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo:
 *   - Melhor caso e caso médio: O(N log N)
 *   - Pior caso: O(N^2) (extremamente improvável com shuffle)
 * Complexidade de Espaço: O(log N) na pilha de recursão (O(N) no pior caso) - In-place.
 * Estável: Não.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }
#define CUTOFF 10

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

static void shuffle(Item *a, int lo, int hi) {
    srand((unsigned int)time(NULL));
    for (int i = hi; i > lo; i--) {
        int j = lo + rand() % (i - lo + 1);
        exch(a[i], a[j]);
    }
}

static int median_of_3(Item *a, int lo, int hi) {
    int mid = lo + (hi - lo) / 2;
    if (less(a[mid], a[lo])) exch(a[lo], a[mid]);
    if (less(a[hi], a[lo]))  exch(a[lo], a[hi]);
    if (less(a[hi], a[mid])) exch(a[mid], a[hi]);
    return mid;
}

static int partition(Item *a, int lo, int hi) {
    int i = lo, j = hi + 1;
    Item v = a[lo];
    while (1) {
        while (less(a[++i], v)) {
            if (i == hi) break;
        }
        while (less(v, a[--j])) {
            if (j == lo) break;
        }
        if (i >= j) break;
        exch(a[i], a[j]);
    }
    exch(a[lo], a[j]);
    return j;
}

static void quick_sort_rec(Item *a, int lo, int hi) {
    if (hi <= lo + CUTOFF - 1) {
        insert_sort(a, lo, hi);
        return;
    }
    int med = median_of_3(a, lo, hi);
    exch(a[lo], a[med]);

    int j = partition(a, lo, hi);
    quick_sort_rec(a, lo, j - 1);
    quick_sort_rec(a, j + 1, hi);
}

void quick_sort(Item *a, int lo, int hi) {
    shuffle(a, lo, hi);
    quick_sort_rec(a, lo, hi);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {33, 10, 55, 71, 29, 3, 18, 44, 90, 2, 14, 67, 8, 25};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    quick_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
