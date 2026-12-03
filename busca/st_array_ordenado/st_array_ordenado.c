/*
 * Tabela de Símbolos com Busca Binária em Array Ordenado
 * Referência: TBO - Aula 09 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Suporta operações ordenadas (min, max, floor, ceiling, rank) de forma eficiente.
 * Complexidade de Tempo:
 *   - Busca (get), rank, floor, ceiling: O(log N)
 *   - Inserção (put) e Remoção (delete): O(N) (devido ao deslocamento de elementos)
 *   - min / max / select: O(1)
 * Complexidade de Espaço: O(N).
 */

#include <stdio.h>
#include <stdlib.h>

typedef char Key;
typedef int Value;
#define NULL_Value (-1)
#define MAX_CAP 100

static Key keys[MAX_CAP];
static Value vals[MAX_CAP];
static int N = 0;

int ST_rank(Key key) {
    int lo = 0, hi = N - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (key < keys[mid])      hi = mid - 1;
        else if (key > keys[mid]) lo = mid + 1;
        else                      return mid;
    }
    return lo;
}

Value ST_get(Key key) {
    if (N == 0) return NULL_Value;
    int i = ST_rank(key);
    if (i < N && keys[i] == key) return vals[i];
    return NULL_Value;
}

void ST_put(Key key, Value val) {
    int i = ST_rank(key);
    if (i < N && keys[i] == key) {
        vals[i] = val;
        return;
    }
    if (N >= MAX_CAP) return;
    for (int j = N; j > i; j--) {
        keys[j] = keys[j - 1];
        vals[j] = vals[j - 1];
    }
    keys[i] = key;
    vals[i] = val;
    N++;
}

int main(void) {
    const char *input = "SEARCHEXAMPLE";
    for (int i = 0; input[i] != '\0'; i++) {
        ST_put(input[i], i);
    }

    printf("Tabela ordenada:\n");
    for (int i = 0; i < N; i++) {
        printf("  %c -> %d\n", keys[i], vals[i]);
    }
    printf("get('R') = %d, rank('M') = %d\n", ST_get('R'), ST_rank('M'));
    return 0;
}
