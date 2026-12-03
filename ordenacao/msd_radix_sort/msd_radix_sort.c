/*
 * MSD (Most Significant Digit) Radix Sort para Strings de Tamanho Variável
 * Referência: TBO - Aula 08 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Particiona da esquerda para a direita usando Key-Indexed Counting e cutoff para Insertion Sort.
 * Complexidade de Tempo:
 *   - Melhor caso / aleatório: O(N log_R N) (sub-linear no total de caracteres)
 *   - Pior caso: O(W * (N + R)), onde W é o comprimento médio/máximo das chaves
 * Complexidade de Espaço: O(N + D * R), onde D é a profundidade da recursão - Não é in-place.
 * Estável: Sim.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R 256
#define CUTOFF 15

static int char_at(const char *s, int d) {
    int len = (int)strlen(s);
    return (d < len) ? (unsigned char)s[d] : -1;
}

static int less_from(const char *v, const char *w, int d) {
    return strcmp(v + d, w + d) < 0;
}

static void insert_sort_from(char **a, int lo, int hi, int d) {
    for (int i = lo + 1; i <= hi; i++) {
        char *v = a[i];
        int j = i;
        while (j > lo && less_from(v, a[j - 1], d)) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = v;
    }
}

static void rec_msd(char **a, char **aux, int lo, int hi, int d) {
    if (hi <= lo + CUTOFF - 1) {
        insert_sort_from(a, lo, hi, d);
        return;
    }

    int *count = calloc((size_t)(R + 2), sizeof(int));
    if (!count) return;

    // 1. Contar frequências (char -1 mapeado para índice 1)
    for (int i = lo; i <= hi; i++) {
        count[char_at(a[i], d) + 2]++;
    }
    // 2. Acumular
    for (int r = 0; r < R + 1; r++) {
        count[r + 1] += count[r];
    }
    // 3. Mover para auxiliar
    for (int i = lo; i <= hi; i++) {
        aux[count[char_at(a[i], d) + 1]++] = a[i];
    }
    // 4. Copiar de volta
    for (int i = lo; i <= hi; i++) {
        a[i] = aux[i - lo];
    }

    // 5. Ordenar recursivamente cada partição (r = 0..R-1 corresponde a chars 0..255)
    for (int r = 0; r < R; r++) {
        rec_msd(a, aux, lo + count[r], lo + count[r + 1] - 1, d + 1);
    }

    free(count);
}

void msd_radix_sort(char **a, int n) {
    char **aux = malloc((size_t)n * sizeof(char *));
    if (!aux) return;
    rec_msd(a, aux, 0, n - 1, 0);
    free(aux);
}

int main(void) {
    char *words[] = {
        "she", "sells", "seashells", "by", "the", "sea", "shore",
        "the", "shells", "she", "sells", "are", "surely", "seashells"
    };
    int n = (int)(sizeof(words) / sizeof(words[0]));

    printf("Antes:\n");
    for (int i = 0; i < n; i++) printf("  %s\n", words[i]);

    msd_radix_sort(words, n);

    printf("\nDepois:\n");
    for (int i = 0; i < n; i++) printf("  %s\n", words[i]);
    return 0;
}
