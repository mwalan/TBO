/*
 * Merge Sort Top-Down (Recursivo, com cutoff para Insertion Sort e otimização de merge)
 * Referência: TBO - Aula 05 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo: O(N log N) em todos os casos (melhor, médio e pior).
 * Complexidade de Espaço: O(N) - Não é in-place (requer vetor auxiliar).
 * Estável: Sim.
 */

#include <stdio.h>
#include <stdlib.h>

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

static void merge_sort_rec(Item *a, Item *aux, int lo, int hi) {
    if (hi <= lo + CUTOFF - 1) {
        insert_sort(a, lo, hi);
        return;
    }
    int mid = lo + (hi - lo) / 2;
    merge_sort_rec(a, aux, lo, mid);
    merge_sort_rec(a, aux, mid + 1, hi);

    // Otimização: se já está ordenado, pula o merge
    if (!less(a[mid + 1], a[mid])) return;

    merge(a, aux, lo, mid, hi);
}

void merge_sort(Item *a, int lo, int hi) {
    int n = (hi - lo) + 1;
    Item *aux = malloc((size_t)n * sizeof(Item));
    if (!aux) return;
    merge_sort_rec(a, aux - lo, lo, hi);
    free(aux);
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {38, 27, 43, 3, 9, 82, 10, 15, 22, 1, 7, 50, 19, 4};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    merge_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
