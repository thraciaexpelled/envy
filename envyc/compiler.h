#ifndef ENVYC_COMPILER_H
#define ENVYC_COMPILER_H

#include <stdbool.h>

typedef struct
{
  char *source;
  char *output_filename; // TODO(!): use getopt to get output filename
} e_cc_t;

int start_compiling(e_cc_t *e);

#endif