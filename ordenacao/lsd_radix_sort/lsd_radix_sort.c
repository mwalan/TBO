/*
 * LSD (Least Significant Digit) Radix Sort
 * Referência: TBO - Aula 08 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Ordena strings de tamanho fixo W da direita para a esquerda usando Key-Indexed Counting.
 * (Também excelente para inteiros de tamanho fixo em bytes.)
 *
 * Complexidade de Tempo: O(W * (N + R)) em todos os casos.
 * Complexidade de Espaço: O(N + R) - Não é in-place.
 * Estável: Sim.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R 256

void lsd_radix_sort(char **a, int n, int W) {
    char **aux = malloc((size_t)n * sizeof(char *));
    int count[R + 1];
    if (!aux) return;

    for (int d = W - 1; d >= 0; d--) {
        memset(count, 0, sizeof(count));

        // 1. Contar frequências
        for (int i = 0; i < n; i++) {
            count[(unsigned char)a[i][d] + 1]++;
        }
        // 2. Frequências acumuladas
        for (int r = 0; r < R; r++) {
            count[r + 1] += count[r];
        }
        // 3. Mover para auxiliar
        for (int i = 0; i < n; i++) {
            aux[count[(unsigned char)a[i][d]]++] = a[i];
        }
        // 4. Copiar de volta
        for (int i = 0; i < n; i++) {
            a[i] = aux[i];
        }
    }

    free(aux);
}

int main(void) {
    char *words[] = {
        "dab", "add", "cab", "fad", "fee", "bad",
        "dad", "bee", "fed", "bed", "ebb", "ace"
    };
    int n = (int)(sizeof(words) / sizeof(words[0]));
    int W = 3;

    printf("Antes:  ");
    for (int i = 0; i < n; i++) printf("%s ", words[i]);
    printf("\n");

    lsd_radix_sort(words, n, W);

    printf("Depois: ");
    for (int i = 0; i < n; i++) printf("%s ", words[i]);
    printf("\n");
    return 0;
}
