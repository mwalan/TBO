# Técnicas de Busca e Ordenação (TBO) — UFES

Repositório com implementações em **C** dos algoritmos de **ordenação** e **busca** estudados na disciplina **Técnicas de Busca e Ordenação (TBO)** — Departamento de Informática (DI), Universidade Federal do Espírito Santo (UFES), baseado no livro *Algorithms in C* (3ª edição, Robert Sedgewick).

Cada algoritmo está isolado em sua própria pasta contendo seu arquivo `.c` autocontido (com função `main` de demonstração) e seu próprio **`Makefile`** (com alvos `all`, `run` e `clean`), além de um `Makefile` na raiz para compilar ou limpar todo o repositório de uma vez.

---

## Estrutura do Repositório

```text
TBO_UFES_Algoritmos/
├── Makefile
├── README.md
├── ordenacao/
│   ├── selection_sort/          (selection_sort.c + Makefile)
│   ├── insertion_sort/          (insertion_sort.c + Makefile)
│   ├── shell_sort/              (shell_sort.c + Makefile)
│   ├── merge_sort_top_down/     (merge_sort_top_down.c + Makefile)
│   ├── merge_sort_bottom_up/    (merge_sort_bottom_up.c + Makefile)
│   ├── quick_sort/              (quick_sort.c + Makefile)
│   ├── quick_sort_iterativo/    (quick_sort_iterativo.c + Makefile)
│   ├── quick_sort_3way/         (quick_sort_3way.c + Makefile)
│   ├── dual_pivot_quick_sort/   (dual_pivot_quick_sort.c + Makefile)
│   ├── heap_sort/               (heap_sort.c + Makefile)
│   ├── intro_sort/              (intro_sort.c + Makefile)
│   ├── key_indexed_counting/    (key_indexed_counting.c + Makefile)
│   ├── lsd_radix_sort/          (lsd_radix_sort.c + Makefile)
│   ├── msd_radix_sort/          (msd_radix_sort.c + Makefile)
│   ├── radix_quick_sort_3way/   (radix_quick_sort_3way.c + Makefile)
│   └── binary_quick_sort/       (binary_quick_sort.c + Makefile)
└── busca/
    ├── busca_linear/            (busca_linear.c + Makefile)
    ├── busca_binaria/           (busca_binaria.c + Makefile)
    ├── bfs/                     (bfs.c + Makefile)
    ├── dfs/                     (dfs.c + Makefile)
    ├── st_lista_encadeada/      (st_lista_encadeada.c + Makefile)
    ├── st_array_ordenado/       (st_array_ordenado.c + Makefile)
    ├── bst/                     (bst.c + Makefile)
    ├── llrb_tree/               (llrb_tree.c + Makefile)
    ├── b_tree/                  (b_tree.c + Makefile)
    ├── hash_separate_chaining/  (hash_separate_chaining.c + Makefile)
    └── hash_linear_probing/     (hash_linear_probing.c + Makefile)
```

## Como Compilar e Executar

### Executando um algoritmo específico (via Makefile individual)

Entre na pasta do algoritmo desejado e use `make`, `make run` ou `make clean`:

```bash
cd ordenacao/merge_sort_top_down
make        # compila o executável
make run    # compila (se necessário) e executa
make clean  # remove o executável
```

### Compilando ou limpando todos os algoritmos (via Makefile da raiz)

Na raiz do repositório:

```bash
make all    # compila todos os 27 algoritmos
make clean  # remove todos os executáveis gerados
```

---

## 1. Algoritmos de Ordenação (`ordenacao/`)

### Tabela Comparativa (Notação Big-O)

| Algoritmo | Arquivo | Melhor Caso | Caso Médio | Pior Caso | Espaço Extra | In-Place? | Estável? |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Selection Sort** | `selection_sort.c` | $O(N^2)$ | $O(N^2)$ | $O(N^2)$ | $O(1)$ | Sim | Não |
| **Insertion Sort** | `insertion_sort.c` | $O(N)$ | $O(N^2)$ | $O(N^2)$ | $O(1)$ | Sim | Sim |
| **Shell Sort** ($3x+1$) | `shell_sort.c` | $O(N \log N)$ | — | $O(N^{3/2})$ | $O(1)$ | Sim | Não |
| **Merge Sort (Top-Down)** | `merge_sort_top_down.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N \log N)$ | $O(N)$ | Não | Sim |
| **Merge Sort (Bottom-Up)** | `merge_sort_bottom_up.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N \log N)$ | $O(N)$ | Não | Sim |
| **Quick Sort Clássico** | `quick_sort.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N^2)$ | $O(\log N)$ | Sim | Não |
| **Quick Sort Iterativo** | `quick_sort_iterativo.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N^2)$ | $O(\log N)$ | Sim | Não |
| **3-Way Quick Sort** | `quick_sort_3way.c` | $O(N)$ | $O(N \log N)$ | $O(N^2)$ | $O(\log N)$ | Sim | Não |
| **Dual-Pivot Quick Sort** | `dual_pivot_quick_sort.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N^2)$ | $O(\log N)$ | Sim | Não |
| **Heap Sort** | `heap_sort.c` | $O(N)$* | $O(N \log N)$ | $O(N \log N)$ | $O(1)$ | Sim | Não |
| **Intro Sort** | `intro_sort.c` | $O(N \log N)$ | $O(N \log N)$ | $O(N \log N)$ | $O(\log N)$ | Sim | Não |
| **Key-Indexed Counting** | `key_indexed_counting.c` | $O(N + R)$ | $O(N + R)$ | $O(N + R)$ | $O(N + R)$ | Não | Sim |
| **LSD Radix Sort** | `lsd_radix_sort.c` | $O(W(N + R))$ | $O(W(N + R))$ | $O(W(N + R))$ | $O(N + R)$ | Não | Sim |
| **MSD Radix Sort** | `msd_radix_sort.c` | $O(N \log_R N)$ | $O(N \log_R N)$ | $O(W(N + R))$ | $O(N + D \cdot R)$ | Não | Sim |
| **3-Way Radix Quick Sort** | `radix_quick_sort_3way.c` | $O(N \log N)$ | $O(N \log N)$ | $O(W \cdot N \log R)$ | $O(\log N + W)$ | Sim | Não |
| **Binary Quick Sort** | `binary_quick_sort.c` | $O(W \cdot N)$ | $O(W \cdot N)$ | $O(W \cdot N)$ | $O(W)$ | Sim | Não |

> *Legenda:* $N$ = número de elementos; $R$ = tamanho do alfabeto (radix); $W$ = comprimento das chaves (em caracteres ou bits); $D$ = profundidade máxima da recursão. \*Heap Sort atinge $O(N)$ quando todas as chaves são iguais.

---

### Descrição dos Algoritmos de Ordenação

* **Selection Sort (`selection_sort.c`)**: A cada iteração $i$, percorre o sub-array à direita para encontrar a menor chave restante e a troca com `a[i]`. Faz no máximo $N$ trocas (movimentação mínima de dados), porém é insensível à entrada e sempre realiza $pprox N^2/2$ comparações — **$O(N^2)$**.
* **Insertion Sort (`insertion_sort.c`)**: Varre o array da esquerda para a direita inserindo cada elemento na sua posição correta entre os elementos já ordenados à esquerda. A implementação inclui sentinela e deslocamento de elementos. Excelente para arrays pequenos ou parcialmente ordenados (**$O(N)$** no melhor caso, **$O(N^2)$** no caso médio/pior).
* **Shell Sort (`shell_sort.c`)**: Generalização do Insertion Sort que realiza *h-sorting* (ordenação com passos de distância $h$) para uma sequência decrescente de incrementos até $h = 1$. Usa a sequência de Knuth ($3x + 1$: 1, 4, 13, 40, ...), reduzindo o pior caso para **$O(N^{3/2})$**.
* **Merge Sort Top-Down (`merge_sort_top_down.c`)**: Algoritmo de divisão e conquista que divide o array ao meio recursivamente, ordena cada metade e as intercala (*merge*) em tempo linear. Inclui *cutoff* para Insertion Sort em sub-arrays pequenos e verificação para pular o *merge* quando já ordenado. Garante **$O(N \log N)$** no pior caso e é estável, mas exige **$O(N)$** de memória auxiliar.
* **Merge Sort Bottom-Up (`merge_sort_bottom_up.c`)**: Versão iterativa (não-recursiva) do Merge Sort. Realiza passadas de *merge* em sub-arrays de tamanho 1, depois 2, 4, 8, etc. Mantém complexidade **$O(N \log N)$** e espaço **$O(N)$**.
* **Quick Sort Clássico (`quick_sort.c`)**: Embaralha (*shuffle*) o array para garantia probabilística, escolhe o pivô por mediana de 3, particiona o array *in-place* (elementos $\le$ pivô à esquerda, $\ge$ à direita) e ordena as partições recursivamente com *cutoff* para Insertion Sort. Na prática é um dos mais rápidos (**$O(N \log N)$** no caso médio, **$O(N^2)$** no pior caso).
* **Quick Sort Iterativo (`quick_sort_iterativo.c`)**: Substitui a recursão por uma pilha explícita. Sempre empilha o maior sub-array primeiro para processar o menor antes, garantindo que o uso de espaço na pilha nunca ultrapasse **$O(\log N)$**.
* **3-Way Quick Sort (`quick_sort_3way.c`)**: Particiona o array em três regiões ($< v$, $= v$ e $> v$) seguindo a solução de Dijkstra para o *Dutch National Flag Problem*. Reduz o tempo para **$O(N)$** quando há um número constante de chaves distintas (muitas duplicatas).
* **Dual-Pivot Quick Sort (`dual_pivot_quick_sort.c`)**: Proposto por Yaroslavskiy (usado no `Arrays.sort()` do Java para primitivos). Utiliza dois pivôs ($p_1 \le p_2$) para dividir o array em três sub-arrays, reduzindo *cache misses*. Complexidade média **$O(N \log N)$** e pior caso **$O(N^2)$**.
* **Heap Sort (`heap_sort.c`)**: Constrói um *max-heap* *in-place* (método *bottom-up* com `fix_down`) e repetidamente troca a raiz (maior elemento) com o fim do array, reduzindo o heap e restaurando sua propriedade. É ótimo em tempo de pior caso (**$O(N \log N)$**) e espaço (**$O(1)$**).
* **Intro Sort (`intro_sort.c`)**: Algoritmo híbrido (usado na C++ STL e .NET). Inicia como Quick Sort, alterna para Heap Sort caso a profundidade da recursão ultrapasse $2 \lg N$ (evitando o pior caso quadrático) e usa Insertion Sort para partições pequenas ($\le 16$). Garante **$O(N \log N)$** *in-place*.
* **Key-Indexed Counting (`key_indexed_counting.c`)**: Ordenação sem comparações para chaves inteiras pequenas no intervalo $[0, R-1]$. Conta frequências, calcula índices acumulados e distribui os itens em tempo linear **$O(N + R)$**. Base dos algoritmos Radix Sort.
* **LSD Radix Sort (`lsd_radix_sort.c`)**: *Least Significant Digit* — ordena chaves de tamanho fixo $W$ da direita para a esquerda aplicando *Key-Indexed Counting* (estável) em cada dígito/caractere. Complexidade **$O(W(N + R))$**.
* **MSD Radix Sort (`msd_radix_sort.c`)**: *Most Significant Digit* — particiona strings de tamanho variável da esquerda para a direita em $R$ *buckets* e ordena recursivamente cada partição, usando *cutoff* para Insertion Sort em sub-arrays pequenos. Pode ser sub-linear (**$O(N \log_R N)$**) em dados aleatórios e **$O(W(N + R))$** no pior caso.
* **3-Way Radix Quick Sort (`radix_quick_sort_3way.c`)**: Combina o particionamento *3-way* do Quick Sort caractere a caractere com a economia de trabalho do MSD (não re-examina prefixos comuns iguais ao pivô). É *in-place*, amigo do *cache* e o método mais eficiente na prática para strings (**$O(N \log N)$** comparações de caracteres no caso médio).
* **Binary Quick Sort (`binary_quick_sort.c`)**: Versão binária ($R = 2$) do MSD Radix Sort para inteiros. Particiona os números bit a bit, do bit mais significativo para o menos significativo, em **$O(W \cdot N)$** (onde $W = 32$ bits).

---

## 2. Algoritmos e Estruturas de Busca (`busca/`)

### Tabela Comparativa (Notação Big-O)

| Algoritmo / Estrutura | Arquivo | Busca (Médio) | Busca (Pior) | Inserção (Médio) | Inserção (Pior) | Remoção (Pior) | Ops. Ordenadas? |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **Busca Linear** | `busca_linear.c` | $O(N)$ | $O(N)$ | — | — | — | Não |
| **Busca Binária** | `busca_binaria.c` | $O(\log N)$ | $O(\log N)$ | — | — | — | Sim |
| **BFS (Grafos)** | `bfs.c` | $O(V + E)$ | $O(V + E)$ | — | — | — | — |
| **DFS (Grafos)** | `dfs.c` | $O(V + E)$ | $O(V + E)$ | — | — | — | — |
| **ST Lista Encadeada** | `st_lista_encadeada.c` | $O(N)$ | $O(N)$ | $O(N)$ | $O(N)$ | $O(N)$ | Não |
| **ST Array Ordenado** | `st_array_ordenado.c` | $O(\log N)$ | $O(\log N)$ | $O(N)$ | $O(N)$ | $O(N)$ | Sim |
| **BST (Árvore Bin. Busca)** | `bst.c` | $O(\log N)$ | $O(N)$ | $O(\log N)$ | $O(N)$ | $O(N)$* | Sim |
| **LLRB Tree (Rubro-Negra)** | `llrb_tree.c` | $O(\log N)$ | $O(\log N)$ | $O(\log N)$ | $O(\log N)$ | $O(\log N)$ | Sim |
| **B-Tree (Árvore B)** | `b_tree.c` | $O(\log_M N)$ | $O(\log_M N)$ | $O(\log_M N)$ | $O(\log_M N)$ | $O(\log_M N)$ | Sim |
| **Hash (Separate Chaining)** | `hash_separate_chaining.c` | $O(1)$ | $O(N)$ | $O(1)$ | $O(N)$ | $O(N)$ | Não |
| **Hash (Linear Probing)** | `hash_linear_probing.c` | $O(1)$ | $O(N)$ | $O(1)$ | $O(N)$ | $O(N)$ | Não |

> *Notas:* Em BFS/DFS, $V$ = vértices e $E$ = arestas (a implementação didática usa matriz de adjacência, portanto $O(V^2)$, sendo $O(V+E)$ com listas de adjacência). Na BST, após muitas remoções usando *Hibbard deletion*, o caso médio degrada para $O(\sqrt{N})$. Nas Tabelas Hash, $O(1)$ médio assume a hipótese de hashing uniforme com fator de carga controlado.

---

### Descrição dos Algoritmos e Estruturas de Busca

* **Busca Linear (`busca_linear.c`)**: Percorre o array elemento por elemento até encontrar a chave desejada ou chegar ao fim. Funciona em arrays desordenados. Complexidade **$O(N)$** no pior caso e **$O(1)$** no melhor.
* **Busca Binária (`busca_binaria.c`)**: Algoritmo de divisão e conquista para arrays ordenados. Compara a chave com o elemento central (`mid = lo + (hi - lo) / 2`) e descarta metade do espaço de busca a cada iteração. Complexidade **$O(\log N)$**.
* **BFS — Busca em Largura (`bfs.c`)**: Caminhamento em grafos que explora todos os vizinhos de um vértice antes de avançar para o próximo nível, usando uma fila (*queue*) e um vetor de visitados para evitar ciclos. Complexidade **$O(V + E)$** (ou **$O(V^2)$** com matriz de adjacência).
* **DFS — Busca em Profundidade (`dfs.c`)**: Caminhamento em grafos que avança o máximo possível por um ramo antes de retroceder (*backtracking*), usando recursão (pilha) e marcação de visitados. Complexidade **$O(V + E)$** (ou **$O(V^2)$** com matriz de adjacência).
* **Tabela de Símbolos em Lista Encadeada (`st_lista_encadeada.c`)**: Implementação elementar de mapa chave-valor usando busca sequencial em uma lista encadeada não ordenada. Simples, porém **$O(N)$** para busca, inserção e remoção.
* **Tabela de Símbolos em Array Ordenado (`st_array_ordenado.c`)**: Mantém vetores paralelos ordenados de chaves e valores. Permite busca, `rank`, `floor` e `ceiling` em **$O(\log N)$** via busca binária, mas inserção e remoção custam **$O(N)$** por conta do deslocamento de elementos.
* **Árvore Binária de Busca — BST (`bst.c`)**: Estrutura dinâmica em árvore onde toda chave à esquerda é menor que a raiz e toda chave à direita é maior. Implementa `get`, `put`, `min`, `floor`, `rank`, caminhamento `in-order` e remoção via *Hibbard deletion*. Caso médio **$O(\log N)$** (inserções aleatórias), pior caso **$O(N)$** (inserções ordenadas).
* **Árvore Rubro-Negra — LLRB (`llrb_tree.c`)**: *Left-Leaning Red-Black BST* (Sedgewick), correspondência 1-1 com árvores 2-3 balanceadas usando arcos vermelhos inclinados à esquerda. Mantém balanceamento automático com rotações (`rotate_left`, `rotate_right`) e `flip_colors`, garantindo **$O(\log N)$** no pior caso para todas as operações.
* **Árvore B — B-Tree (`b_tree.c`)**: Generalização da árvore 2-3 que permite até $M - 1$ chaves por nó, projetada para minimizar acessos a disco (*probes* de páginas) em sistemas de arquivos e bancos de dados. Busca e inserção em **$O(\log_M N)$** *probes*.
* **Tabela Hash com Separate Chaining (`hash_separate_chaining.c`)**: Mapeia chaves para índices via função hash (método de Horner com base prima 251) e resolve colisões armazenando listas encadeadas em cada posição (*bucket*). Atinge **$O(1)$** no caso médio sob hashing uniforme e **$O(N)$** no pior caso.
* **Tabela Hash com Linear Probing (`hash_linear_probing.c`)**: Resolve colisões por endereçamento aberto: se o índice `i` está ocupado, sonda sequencialmente `i+1, i+2, ...`. Mantém a taxa de ocupação $N/M \le 1/2$ via redimensionamento (*rehash*) e faz *rehash* do cluster na remoção. Melhor localidade de *cache*, com **$O(1)$** no caso médio e **$O(N)$** no pior caso.
