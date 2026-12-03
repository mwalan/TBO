/*
 * Shell Sort (com sequência de incrementos de Knuth: 3x + 1)
 * Referência: TBO - Aula 04 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo:
 *   - Melhor caso: O(N log N)
 *   - Pior caso (sequência 3x + 1): O(N^(3/2))
 * Complexidade de Espaço: O(1) - In-place.
 * Estável: Não.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))

void shell_sort(Item *a, int lo, int hi) {
    int h = 1;
    // Sequência de Knuth: 1, 4, 13, 40, 121, 364, ...
    while (h < (hi - lo) / 9) {
        h = 3 * h + 1;
    }

    while (h > 0) {
        // h-sort usando Insertion Sort com passo h
        for (int i = lo + h; i <= hi; i++) {
            int j = i;
            Item v = a[i];
            while (j >= lo + h && less(v, a[j - h])) {
                a[j] = a[j - h];
                j -= h;
            }
            a[j] = v;
        }
        h /= 3;
    }
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {19, 8, 33, 2, 15, 7, 24, 1, 12, 5, 30, 11};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    shell_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
