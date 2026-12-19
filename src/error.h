#ifndef ERROR_H
#define ERROR_H

#include <stdio.h>

#define ERR(msg) fprintf(stderr, "\e[1;31mError: %s (%s:%d)\n\e[0;0m", (msg), __FILE__, __LINE__);

#endif // ERROR_H
