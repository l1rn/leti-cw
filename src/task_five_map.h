#ifndef STORE_UTIL_H
#define STORE_UTIL_H

#include <wchar.h>

typedef struct word_entry {
    wchar_t *value;
    int *arr;
    int count;
    size_t size;
    size_t cap;
} word_entry_t;

typedef struct {
    word_entry_t **items;
    size_t size;
    size_t cap;
} word_entry_list;

// word_entry_t
word_entry_t *create_word_entry(wchar_t *v);
int e_push_back_idx(word_entry_t *e, int idx);


// word_entry_list
word_entry_list *create_word_list(void);
void free_word_list(word_entry_list *l);
void le_sort_fl(word_entry_list *l);
int le_read_sentence(wchar_t *s, int idx, word_entry_list *l);
void print_le(word_entry_list *ens);

#endif // STORE_UTIL_H
