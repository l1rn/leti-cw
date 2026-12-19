#ifndef STRING_UTIL_H
#define STRING_UTIL_H

#include <stddef.h>
#include <wchar.h>

// todo: if the project will be scaled this struct will be replaced with DynamicSentence and
// complete logic moved to DynamicSentence;
// + move vector_t in another module because the logic is becoming overhelming to scale
typedef struct Sentence {
    wchar_t *data;
    size_t len;
    size_t idx;
} Sentence;

typedef struct DynamicSentence {
	Sentence base;
	size_t cap;
} DynamicSentence;

typedef struct Text {
    Sentence *elements;
    size_t size;
    size_t cap; 
} Text;

typedef Text vector_t;
typedef DynamicSentence dsen_t;

// general functions
void *xmalloc(size_t size);
void *xrealloc(void *ptr, size_t size);
wchar_t *xwcsdup(const wchar_t *s);
int to_wslower(wchar_t *ws);

wchar_t *get_wc(char *s);
void free_wc_string(wchar_t *wc_s);
void *grow_array(void *buf, size_t *cap, size_t ar_size, size_t el_size);

// vector_t
vector_t *create_vector(void);
void delete_vector(vector_t *v);

int v_push_back(vector_t *v, wchar_t *el);
int v_remove_at(vector_t *v, size_t idx);
int v_replace_at(vector_t *v, size_t idx, wchar_t *new_el);
int v_el_size(wchar_t *str);
int v_in_vector(vector_t *v, wchar_t *s);

int v_s_lower_cmp(wchar_t *s1, wchar_t *s2, size_t s2_size);

// dsen_t
dsen_t *create_dsen(void);
void delete_dsen(dsen_t *dsen);
int ds_put_changes(dsen_t *dsen, const wchar_t *new_s);

#endif // STRING_UTIL_H
