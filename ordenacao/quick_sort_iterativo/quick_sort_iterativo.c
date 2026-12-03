/*
 * Quick Sort Não-Recursivo (Iterativo com Pilha Explícita)
 * Referência: TBO - Aula 06 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Ordenar o menor sub-array primeiro garante que a pilha nunca exceda O(log N) elementos.
 * Complexidade de Tempo: O(N log N) médio / O(N^2) pior caso.
 * Complexidade de Espaço: O(log N) garantido na pilha auxiliar - In-place.
 * Estável: Não.
 */

#include <stdio.h>
#include <stdlib.h>

typedef int Item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define exch(A, B) { Item t = A; A = B; B = t; }

#define MAX_STACK 128

static int stack[MAX_STACK];
static int top = 0;

static void stack_init(void) { top = 0; }
static int stack_empty(void) { return top == 0; }
static void push(int v) { stack[top++] = v; }
static int pop(void) { return stack[--top]; }
#define push2(A, B) do { push(B); push(A); } while (0)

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

void quick_sort_iterativo(Item *a, int lo, int hi) {
    stack_init();
    push2(lo, hi);

    while (!stack_empty()) {
        lo = pop();
        hi = pop();
        if (hi <= lo) continue;

        int i = partition(a, lo, hi);
        // Empilha o maior sub-array primeiro para processar o menor antes
        if (i - lo > hi - i) {
            push2(lo, i - 1);
            push2(i + 1, hi);
        } else {
            push2(i + 1, hi);
            push2(lo, i - 1);
        }
    }
}

static void print_array(Item *a, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    Item a[] = {42, 17, 8, 99, 23, 5, 61, 14, 3, 77};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("Antes:  ");
    print_array(a, n);

    quick_sort_iterativo(a, 0, n - 1);

    printf("Depois: ");
    print_array(a, n);
    return 0;
}
