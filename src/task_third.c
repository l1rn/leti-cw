#include "task_third.h"
#include "string_util.h"
#include "alphabet.h"
#include <stdlib.h>
#include <wchar.h>

int len_first_word(const wchar_t *s)
{
    size_t i = 0;
    while (s[i] != L'\0' && !is_word_char(s[i]))
        i++;
    size_t n = 0;
    while (is_word_char(s[i + n]))
        n++;
    return n;
}

int cmp_first_word(const void *a, const void *b)
{
    Sentence *pa = (Sentence *)a;
    Sentence *pb = (Sentence *)b;

    int s1_len = len_first_word(pa->data);
    int s2_len = len_first_word(pb->data);

    if (s1_len < s2_len)
        return -1;
    if (s1_len > s2_len)
        return 1;
    if (pa->idx < pb->idx)
	return -1;
    if (pa->idx > pb->idx)
	return 1;
    return 0;
}

void sort_by_first_word(vector_t *v)
{
    if (v == NULL || v->size < 2) {
        return;
    }
    qsort(v->elements, v->size, sizeof(Sentence), cmp_first_word);
}
