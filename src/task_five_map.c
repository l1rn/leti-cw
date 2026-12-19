#include "task_five_map.h"
#include "error.h"
#include "string_util.h"
#include "alphabet.h"
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

// word_entry
void free_word_entry(word_entry_t *e)
{
    free(e->value);
    free(e->arr);
    free(e);
}

word_entry_t *create_word_entry(wchar_t *v)
{
    if (v == NULL) {
        ERR("can't create a word entry because value is NULL");
        return NULL;
    }
	wchar_t *word = xwcsdup(v);
	word_entry_t *e = xmalloc(sizeof(word_entry_t));

	e->size = 0;
	e->cap = 4;
	e->count = 0;
	e->arr = xmalloc(e->cap * sizeof *e->arr);
	e->value = word;
	return e;
}

static int e_idx_is_duplicate(word_entry_t *e, int idx)
{
    for (size_t i = 0; i < e->size; i++) {
        if (e->arr[i] == idx) {
            return 1;
        }
    }
    return 0;
}

int e_push_back_idx(word_entry_t *e, int idx)
{
    if (e == NULL) {
        return -1;
    }
    if (e_idx_is_duplicate(e, idx)) {
        e->count += 1;
        return 0;
    }

    if (e->size >= e->cap) {
        size_t new_cap = e->cap * 2;
        int *tmp = xrealloc(e->arr, new_cap * sizeof *e->arr);
        e->arr = tmp;
        e->cap = new_cap;
    }
    e->arr[e->size++] = idx;
    e->count += 1;
    return 0;
}

// word_entry_list

void free_word_list(word_entry_list *l)
{
    for (size_t i = 0; i < l->size; i++) {
        free_word_entry(l->items[i]);
    }
    free(l->items);
    free(l);
}
static int cmp_we(const void *a, const void *b)
{
    word_entry_t *pa = *(word_entry_t *const *)a;
    word_entry_t *pb = *(word_entry_t *const *)b;
    return wcscmp(pa->value, pb->value);
}

word_entry_list *create_word_list()
{
    word_entry_list *l = xmalloc(sizeof(word_entry_list));
    l->size = 0;
    l->cap = 8;
    l->items = xmalloc(l->cap * sizeof *l->items);
    return l;
}

void le_sort_fl(word_entry_list *l)
{
    if (l == NULL || l->items == NULL || l->size == 0)
        return;
    qsort(l->items, l->size, sizeof(word_entry_t *), cmp_we);
}

int le_is_entry(word_entry_list *entries, wchar_t *word)
{
	for (size_t i = 0; i < entries->size; i++){
		if (wcscmp(entries->items[i]->value, word) == 0)
			return i;
	}
	return -1;
}

int le_is_entry_push(word_entry_list *le, wchar_t *word, int idx){
	int ret = le_is_entry(le, word);
	if(ret != -1){
		if(e_push_back_idx(le->items[ret], idx) == -1){
			ERR("failed to push an item in the list");
			return -1;
		}
		return 0;
	}
	return -1;
}

int le_push_back(word_entry_list *l, wchar_t *value, int idx)
{
    if (l == NULL || value == NULL) {
        return -1;
    } 

    l->items = grow_array(l->items, &l->cap, l->size, sizeof *l->items);

    if(le_is_entry_push(l, value, idx) == 0) return 0;

    word_entry_t *e = create_word_entry(value);
    if (e == NULL) {
        ERR("failed to create an entry");
        return -1;
    }
    if(e_push_back_idx(e, idx) == -1){
	    ERR("failed to push an entry");
	    free_word_entry(e);
	    return -1;
    }

    l->items[l->size++] = e;
    return 0;
}

int le_mapsh_word(const wchar_t *s, size_t len, word_entry_list *entries, int idx){
        wchar_t *w = xmalloc((len + 1) * sizeof *w);
	for (size_t k = 0; k < len; k++){
            w[k] = towlower(s[k]);
	}
        w[len] = L'\0';

	int rc = le_push_back(entries, w, idx);
        free(w);

        if (rc == -1) {
            ERR("failed to push in an entry list");
            return -1;
        }
	return 0;
}

int le_read_sentence(wchar_t *s, int idx, word_entry_list *entries)
{
    if (s == NULL || entries == NULL) {
        ERR("vector->elements is empty");
        return -1;
    }

    size_t i = 0;
    while (s[i] != L'\0') {
	while (s[i] != L'\0' && !is_word_char(s[i])){
		i++;
	}

	size_t start = i;
	while (is_word_char(s[i])){
		    i++;
	}

	size_t len = i - start;

        if (len == 0)
            break;

	if(le_mapsh_word(s + start, len, entries, idx) == -1){
		ERR("failed to map and push a word");
		return -1;
	}
    }
    return 0;
}

