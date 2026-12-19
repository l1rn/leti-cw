#include "io.h"
#include "error.h"
#include "task_five_map.h"
#include "alphabet.h"

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

#define HELP_COLOR L"\e[1;36m" 
#define CLEAN_COLOR L"\e[0;0m"

#define BUFFER_SIZE 1024

wchar_t *grow_buffer(wchar_t *buf, size_t *cap, size_t cur_size){
	if(cur_size + 1 < *cap)
		return buf;

	size_t new_cap = *cap;
	while(new_cap <= cur_size + 1)
		new_cap = new_cap * 2;

	*cap = new_cap;
	return xrealloc(buf, new_cap * sizeof(wchar_t));
}

static int v_is_duplicate(vector_t *v, wchar_t *s)
{
    size_t size_ws = wcslen(s);
    for (size_t i = 0; i < v->size; i++) {
        if (v_s_lower_cmp(v->elements[i].data, s, size_ws)) {
            return 1;
        }
    }
    return 0;
}

static int check_for_end_sentence(wint_t wc, int flag)
{
    return flag == 1 && (wchar_t)wc == L'\n';
}

int split_sentences_into_vector(vector_t *v, wchar_t *wc_buf)
{
    size_t start = 0;
    while (wc_buf[start] != L'\0') {
        while (iswspace(wc_buf[start])) {
            start++;
        }
        if (wc_buf[start] == L'\0') {
            break;
        }

        size_t end = start + wcscspn(wc_buf + start, L".!?");
        if (wc_buf[end] == L'\0') {
            break;
        }
        if (is_terminator(wc_buf[end])) {
            size_t len = end - start + 1;
            wchar_t *cp = xmalloc((len + 1) * sizeof(wchar_t));
            wmemcpy(cp, wc_buf + start, len);
            cp[len] = L'\0';
            if (!v_is_duplicate(v, cp)) {
                if (v_push_back(v, cp) == -1) {
                    free(cp);
                    ERR("failed to push a sentence");
                    return -1;
                }
            }

            free(cp);
        }
        start = end + 1;
    }
    return 0;
}

vector_t *read_text(void)
{
    size_t cap = BUFFER_SIZE;
    wchar_t *buf = xmalloc(cap * sizeof(wchar_t));
    size_t size = 0;

    wint_t wc;
    int flag_was_end = 0;
    while ((wc = fgetwc(stdin)) != WEOF) {
	    buf = grow_buffer(buf, &cap, size);
        if (check_for_end_sentence(wc, flag_was_end)) {
            if (size > 0)
                size--;
            break;
        }
        if (wc == L'\n') {
            flag_was_end = 1;
            buf[size++] = L' ';
        } else {
            flag_was_end = 0;
            buf[size++] = (wchar_t)wc;
        }
    }
    buf[size] = L'\0';

    vector_t *v = create_vector();

    if (v != NULL) {
	    if(split_sentences_into_vector(v, buf) == -1){
		    ERR("failed to split sentences into vector");
		    delete_vector(v);
		    v = NULL;
	    }
    }

    free(buf);
    return v;
}

void print_v(vector_t *v)
{
    for (size_t i = 0; i < v->size; i++) {
        wprintf(L"%ls\n", v->elements[i].data);
    }
}

void print_le(word_entry_list *ens)
{
    if (ens == NULL) {
        ERR("ens is null!");
	return;
    }

    for (size_t i = 0; i < ens->size; i++) {
        wprintf(L"%ls: %d; sentences=", ens->items[i]->value, ens->items[i]->count);
        for (size_t j = 0; j < ens->items[i]->size; j++) {
            if (j + 1 == ens->items[i]->size) {
                wprintf(L"%d", ens->items[i]->arr[j] + 1);

            } else {
                wprintf(L"%d,", ens->items[i]->arr[j] + 1);
            }
        }
        wprintf(L"\n");
    }
}

dsen_t *read_until_newline(void){
	size_t cap = BUFFER_SIZE;
	wchar_t *buf = xmalloc(cap * sizeof(wchar_t));

	wint_t wc;
	size_t size = 0;
	while ((wc = fgetwc(stdin)) != WEOF && wc != L'\n') {
		buf = grow_buffer(buf, &cap, size);	
		buf[size++] = (wchar_t)wc;
	}
	buf = grow_buffer(buf, &cap, size);	
	buf[size] = L'\0';
	dsen_t *ds = create_dsen();
	if(ds_put_changes(ds, buf) == -1){
		ERR("failed to save a dynamic string");
	}
	free(buf);
	return ds;
}

void print_help(void)
{
    wprintf(HELP_COLOR L"0 - Вывод текста после первичной обработки.\n");
    wprintf(L"1 - Замена гласных следующей буквой алфавита.\n");
    wprintf(L"2 - Удаление первого слова в каждом предложении.\n");
    wprintf(L"3 - Сортировка предложений по длине первого слова.\n");
    wprintf(L"4 - Замена каждой цифры введённой строкой.\n");
    wprintf(L"5 - Подсчёт слов и номера предложений, где они встречаются.\n");
    wprintf(L"6 - Вывод справки" CLEAN_COLOR ".\n");
}
