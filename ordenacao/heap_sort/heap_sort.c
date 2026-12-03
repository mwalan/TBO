/*
 * Heap Sort In-Place (Construção Bottom-Up + Sort Down)
 * Referência: TBO - Aula 07 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Algoritmo ótimo em tempo de pior caso e espaço.
 * Complexidade de Tempo: O(N log N) no pior caso e médio (O(N) se todas as chaves forem iguais).
 * Complexidade de Espaço: O(1) - In-place.
 * Estável: Não.
 */

#include <stdio.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }

// Nota: usa indexação 1-based internamente (passando a - 1 para o heap)
static void fix_down(Item *a, int sz, int k) {
    while (2 * k <= sz) {
        int j = 2 * k;
        if (j < sz && less(a[j], a[j + 1])) {
            j++;
        }
        if (!less(a[k], a[j])) {
            break;
        }
        exch(a[k], a[j]);
        k = j;
    }
}

void heap_sort(Item *a, int lo, int hi) {
    int n = hi - lo + 1;
    // Ajusta ponteiro para simular indexação de 1 a N
    Item *pq = a + lo - 1;

    // 1a passada: construção bottom-up do max-heap
    for (int k = n / 2; k >= 1; k--) {
        fix_down(pq, n, k);
    }

    // 2a passada: sort down (troca a raiz com o fim e repara o heap)
    while (n > 1) {
        exch(pq[1], pq[n]);
        fix_down(pq, --n, 1);
    }
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {12, 11, 13, 5, 6, 7, 20, 1, 9, 15};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    heap_sort(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
