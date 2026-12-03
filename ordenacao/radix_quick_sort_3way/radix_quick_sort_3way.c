/*
 * 3-Way Radix Quick Sort (3-Way String Quicksort - Bentley & Sedgewick, 1997)
 * Referência: TBO - Aula 08 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Combina as vantagens do MSD Radix Sort e do Quick Sort: in-place, excelente uso de cache
 * e evita re-examinar prefixos comuns longos.
 *
 * Complexidade de Tempo:
 *   - Caso médio / aleatório: O(N log N) comparações de caracteres
 *   - Pior caso: O(W * N * log R) (ou O(W * N^2) sem aleatorização)
 * Complexidade de Espaço: O(log N + W) na pilha de recursão - In-place.
 * Estável: Não.
 */

#include <stdio.h>
#include <string.h>

static int char_at(const char *s, int d) {
    int len = (int)strlen(s);
    return (d < len) ? (unsigned char)s[d] : -1;
}

static void exch(char **a, int i, int j) {
    char *t = a[i];
    a[i] = a[j];
    a[j] = t;
}

static void quick_sort_3way_str(char **a, int lo, int hi, int d) {
    if (hi <= lo) return;

    int lt = lo, gt = hi;
    int v = char_at(a[lo], d);
    int i = lo + 1;

    while (i <= gt) {
        int t = char_at(a[i], d);
        if (t < v) {
            exch(a, lt++, i++);
        } else if (t > v) {
            exch(a, i, gt--);
        } else {
            i++;
        }
    }

    quick_sort_3way_str(a, lo, lt - 1, d);
    if (v >= 0) {
        quick_sort_3way_str(a, lt, gt, d + 1);
    }
    quick_sort_3way_str(a, gt + 1, hi, d);
}

void radix_quick_sort_3way(char **a, int n) {
    quick_sort_3way_str(a, 0, n - 1, 0);
}

int main(void) {
    char *words[] = {
        "she", "sells", "seashells", "by", "the", "sea", "shore",
        "the", "shells", "she", "sells", "are", "surely", "seashells"
    };
    int n = (int)(sizeof(words) / sizeof(words[0]));

    printf("Antes:\n");
    for (int i = 0; i < n; i++) printf("  %s\n", words[i]);

    radix_quick_sort_3way(words, n);

    printf("\nDepois:\n");
    for (int i = 0; i < n; i++) printf("  %s\n", words[i]);
    return 0;
}
