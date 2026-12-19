#include "string_util.h"
#include "error.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

// general functions
// todo: replace malloc with this function to optimize code readability
void *xmalloc(size_t size){
	void *p = malloc(size);
	if(p == NULL){
		ERR("Failed to allocate pointer or Out of memory");
		exit(EXIT_FAILURE);
	}
	return p;
}

void *xrealloc(void *ptr, size_t size){
	void *tmp = realloc(ptr, size);
	if(tmp == NULL){
		ERR("Failed to reallocate pointer or Out of memory");
		exit(EXIT_FAILURE);
	}
	return tmp;
}

wchar_t *xwcsdup(const wchar_t *s){
	wchar_t *p = wcsdup(s);
	if (p == NULL) {
		ERR("Out of memory");
		exit(EXIT_FAILURE);
	}
	return p;
}

int to_wslower(wchar_t *ws){
	if(ws == NULL){
		return -1;
	}
	for(size_t i = 0; i < wcslen(ws); i++){
		towlower(ws[i]);
	}
	return 0;
}

void *grow_array(void *buf, size_t *cap, size_t ar_size, size_t el_size){
	if(ar_size < *cap){
		return buf;
	}

	size_t new_cap = (*cap == 0) ? 4 : *cap;
	while(new_cap <= ar_size){
		new_cap *= 2;	
	}
	
	void *tmp = xrealloc(buf, new_cap * el_size);
	*cap = new_cap;

	return tmp;
}

wchar_t *get_wc(char *c)
{
    if (c == NULL)
        return NULL;

    size_t c_size = mbstowcs(NULL, c, 0);
    if (c_size == (size_t)-1) {
        return NULL;
    }

    size_t slots = c_size + 1;
    wchar_t *wc = xmalloc(slots * sizeof(wchar_t));

    size_t n = mbstowcs(wc, c, slots);
    if (n == (size_t)-1) {
        free(wc);
        return NULL;
    }
    return wc;
}

void free_wc_string(wchar_t *wc_s)
{
    free(wc_s);
}

// vector_t
int v_s_lower_cmp(wchar_t *s1, wchar_t *s2, size_t s2_size)
{
    if (wcslen(s1) != s2_size)
        return 0;
    for (size_t i = 0; i < s2_size; i++) {
        if (towlower(s1[i]) != towlower(s2[i])) {
            return 0;
        }
    }
    return 1;
}

vector_t *create_vector(void)
{
    vector_t *v = xmalloc(sizeof(vector_t));
    v->size = 0;
    v->cap = 4;
    v->elements = xmalloc(v->cap * sizeof(Sentence));
    if (v->elements == NULL) {
        free(v);
        return NULL;
    }
    return v;
}

void delete_vector(vector_t *v)
{
    if (v == NULL) {
        return;
    }
    for (size_t i = 0; i < v->size; i++) {
        free(v->elements[i].data);
    }
    free(v->elements);
    free(v);
}

int v_el_size(wchar_t *str)
{
    if (str == NULL) {
        return -1;
    }

    int count = 0;
    int flag = 0;
    for (size_t i = 0; i < wcslen(str); i++) {
        if (iswspace(str[i])) {
            flag = 0;
        } else {
            if (flag == 0) {
                count++;
                flag = 1;
            }
        }
    }
    return count;
}

int v_push_back(vector_t *v, wchar_t *el)
{
    if (v == NULL || el == NULL) {
        return -1;
    }

    v->elements = grow_array(v->elements, &v->cap, v->size, sizeof(Sentence));

    size_t cp_size = wcslen(el) + 1;
    wchar_t *cp = xmalloc(cp_size * sizeof(wchar_t));

    wcscpy(cp, el);
    v->elements[v->size].data = cp;
    v->elements[v->size].len = cp_size - 1;
    v->elements[v->size].idx = v->size;
    v->size++;
    return 0;
}

int v_remove_at(vector_t *v, size_t idx)
{
    if (v == NULL || idx >= v->size)
        return -1;

    free(v->elements[idx].data);
    for (size_t i = idx; i < v->size - 1; i++) {
        v->elements[i] = v->elements[i + 1];
    }
    v->size--;
    return 0;
}

int v_replace_at(vector_t *v, size_t idx, wchar_t *new_el)
{
    if (v == NULL || idx >= v->size || new_el == NULL) {
        return -1;
    }

    free(v->elements[idx].data);
    v->elements[idx].data = new_el;
    v->elements[idx].len = wcslen(new_el);

    return 0;
}

// dsen_t
dsen_t *create_dsen(void){
	dsen_t *ds = xmalloc(sizeof(dsen_t));
	ds->cap = 4;
	ds->base.len = 0;
	ds->base.data = xmalloc(ds->cap * sizeof(wchar_t));
	ds->base.data[0] = L'\0';
	return ds;
}

void delete_dsen(dsen_t *dsen){
	if(dsen == NULL) return;
	free(dsen->base.data);
        free(dsen);
}

int ds_put_changes(dsen_t *dsen, const wchar_t *new_s){
	if(dsen == NULL || new_s == NULL){
		return -1;
	}
	size_t new_len = wcslen(new_s);

	dsen->base.data = grow_array(dsen->base.data, &dsen->cap, new_len + 1, sizeof(wchar_t));
	wcscpy(dsen->base.data, new_s);	
	dsen->base.len = new_len;
	return 0;
}
