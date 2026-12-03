/*
 * Tabela de Símbolos com Busca Sequencial em Lista Encadeada Não Ordenada
 * Referência: TBO - Aula 09 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Complexidade de Tempo:
 *   - Busca (get): O(N) pior caso / O(N) médio (~ N/2)
 *   - Inserção (put): O(N) (precisa buscar se a chave já existe)
 *   - Remoção (delete): O(N)
 * Complexidade de Espaço: O(N).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char Key;
typedef int Value;
#define NULL_Value (-1)

typedef struct node {
    Key key;
    Value val;
    struct node *next;
} Node;

static Node *first = NULL;

Value ST_get(Key key) {
    for (Node *x = first; x != NULL; x = x->next) {
        if (x->key == key) return x->val;
    }
    return NULL_Value;
}

void ST_put(Key key, Value val) {
    for (Node *x = first; x != NULL; x = x->next) {
        if (x->key == key) {
            x->val = val;
            return;
        }
    }
    Node *n = malloc(sizeof(Node));
    if (!n) return;
    n->key = key;
    n->val = val;
    n->next = first;
    first = n;
}

void ST_delete(Key key) {
    Node *prev = NULL, *curr = first;
    while (curr != NULL) {
        if (curr->key == key) {
            if (prev == NULL) first = curr->next;
            else prev->next = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void ST_finish(void) {
    while (first != NULL) {
        Node *tmp = first;
        first = first->next;
        free(tmp);
    }
}

int main(void) {
    const char *keys = "SEARCHEXAMPLE";
    for (int i = 0; keys[i] != '\0'; i++) {
        ST_put(keys[i], i);
    }

    printf("Valor de 'E': %d\n", ST_get('E'));
    printf("Valor de 'A': %d\n", ST_get('A'));
    printf("Valor de 'Z': %d\n", ST_get('Z'));

    ST_delete('E');
    printf("Valor de 'E' apos delete: %d\n", ST_get('E'));

    ST_finish();
    return 0;
}
