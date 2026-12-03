/*
 * Key-Indexed Counting (Contagem Indexada por Chaves / Counting Sort)
 * Referência: TBO - Aula 08 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Ordena chaves inteiras pequenas no intervalo [0, R - 1] sem comparações.
 * Complexidade de Tempo: O(N + R) em todos os casos.
 * Complexidade de Espaço: O(N + R) - Não é in-place.
 * Estável: Sim.
 */

#include <stdio.h>
#include <stdlib.h>

void key_indexed_counting(int *a, int n, int R) {
    int *count = calloc((size_t)(R + 1), sizeof(int));
    int *aux = malloc((size_t)n * sizeof(int));
    if (!count || !aux) {
        free(count);
        free(aux);
        return;
    }

    // Passo 1: Contar frequências
    for (int i = 0; i < n; i++) {
        count[a[i] + 1]++;
    }

    // Passo 2: Computar frequências acumuladas (índices iniciais)
    for (int r = 0; r < R; r++) {
        count[r + 1] += count[r];
    }

    // Passo 3: Distribuir os itens no array auxiliar
    for (int i = 0; i < n; i++) {
        aux[count[a[i]]++] = a[i];
    }

    // Passo 4: Copiar de volta para o array original
    for (int i = 0; i < n; i++) {
        a[i] = aux[i];
    }

    free(count);
    free(aux);
}

int main(void) {
    // Exemplo com R = 6 (valores de 0 a 5, correspondendo a 'a'..'f')
    int a[] = {3, 0, 2, 5, 5, 1, 3, 1, 5, 1, 4, 0};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    int R = 6;

    printf("Antes:  ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");

    key_indexed_counting(a, n, R);

    printf("Depois: ");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
