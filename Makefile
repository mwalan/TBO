SUBDIRS = \
	busca/b_tree \
	busca/bfs \
	busca/bst \
	busca/busca_binaria \
	busca/busca_linear \
	busca/dfs \
	busca/hash_linear_probing \
	busca/hash_separate_chaining \
	busca/llrb_tree \
	busca/st_array_ordenado \
	busca/st_lista_encadeada \
	ordenacao/binary_quick_sort \
	ordenacao/dual_pivot_quick_sort \
	ordenacao/heap_sort \
	ordenacao/insertion_sort \
	ordenacao/intro_sort \
	ordenacao/key_indexed_counting \
	ordenacao/lsd_radix_sort \
	ordenacao/merge_sort_bottom_up \
	ordenacao/merge_sort_top_down \
	ordenacao/msd_radix_sort \
	ordenacao/quick_sort \
	ordenacao/quick_sort_3way \
	ordenacao/quick_sort_iterativo \
	ordenacao/radix_quick_sort_3way \
	ordenacao/selection_sort \
	ordenacao/shell_sort

.PHONY: all clean

all:
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir all || exit 1; \
	done

clean:
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done
