#ifndef ALPHABET_H
#define ALPHABET_H

#include <stddef.h>
#include <wchar.h>

extern const wchar_t EN_LOWER[];
extern const wchar_t EN_VOWELS[];
extern const size_t EN_L_SIZE;
extern const size_t EN_VOW_SIZE;

extern const wchar_t RU_LOWER[];
extern const wchar_t RU_VOWELS[];
extern const size_t RU_L_SIZE;
extern const size_t RU_VOW_SIZE;

extern const wchar_t SPECIAL_SIGNS[];
extern const size_t SPECIAL_SIGNS_SIZE;

int is_word_char(wchar_t c);
int is_terminator(wchar_t wc);

#endif // ALPHABET_H
