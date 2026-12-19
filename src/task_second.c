#include "task_second.h"
#include "alphabet.h"
#include "error.h"
#include "string_util.h"
#include "alphabet.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wctype.h>

void delete_first_word(wchar_t *s)
{
    size_t i = 0;
    while (s[i] != L'\0' && !is_word_char(s[i]))
        i++;

    while (is_word_char(s[i])) {
        i++;
    }

    while (s[i] != L'\0' && !is_word_char(s[i]))
        i++;

    if (s[i] == L'\0') {
        s[0] = L'\0';
        return;
    }
    wmemmove(s, s + i, wcslen(s + i) + 1);
}
