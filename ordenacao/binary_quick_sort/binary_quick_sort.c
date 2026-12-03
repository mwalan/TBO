/*
 * Binary Quick Sort (Quick Sort Binário / Radix Exchange Sort)
 * Referência: TBO - Aula 08 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Versão binária (R = 2) do MSD Radix Sort para inteiros não-negativos: particiona bit a bit.
 * Complexidade de Tempo: O(W * N), onde W é o número de bits da palavra (ex: 32 bits).
 * Complexidade de Espaço: O(W) na pilha de recursão - In-place.
 * Estável: Não.
 */

#include <stdio.h>
#include <stdint.h>

typedef uint32_t Item;
#define BITS_PER_WORD 32
#define bit(A, B) (((A) >> (BITS_PER_WORD - ((B) + 1))) & 1U)
#define exch(A, B) { Item t = A; A = B; B = t; }

static void bin_quick_sort_rec(Item *a, int lo, int hi, int d) {
    if (hi <= lo || d >= BITS_PER_WORD) return;

    int i = lo, j = hi;
    while (i != j) {
        while (bit(a[i], d) == 0 && i < j) i++;
        while (bit(a[j], d) == 1 && j > i) j--;
        exch(a[i], a[j]);
    }
    if (bit(a[hi], d) == 0) {
        j++;
    }
    bin_quick_sort_rec(a, lo, j - 1, d + 1);
    bin_quick_sort_rec(a, j, hi, d + 1);
}

void binary_quick_sort(Item *a, int n) {
    bin_quick_sort_rec(a, 0, n - 1, 0);
}

int main(void) {
    Item a[] = {42, 7, 1024, 3, 255, 16, 0, 99, 512, 8};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    for (int i = 0; i < n; i++) printf("%u ", a[i]);
    printf("\n");

    binary_quick_sort(a, n);

    printf("Depois: ");
    for (int i = 0; i < n; i++) printf("%u ", a[i]);
    printf("\n");
    return 0;
}
