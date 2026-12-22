#ifndef PARSER_H
#define PARSER_H

#include "isa.h"

#define MAX_LABEL_LEN 64

/* return 0 if ok, -1 if error */
int parse_file(const char *path, Program *out);

#endif
