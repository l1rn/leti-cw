#ifndef INPUT_OUTPUT_H
#define INPUT_OUTPUT_H

#include "string_util.h"
#include "task_five_map.h"

vector_t *read_text(void);
dsen_t *read_until_newline(void);

void print_v(vector_t *v);
void print_le(word_entry_list *l);
void print_help(void);

#endif // INPUT_OUTPUT_H
