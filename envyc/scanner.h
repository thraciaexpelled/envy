#ifndef ENVYC_SCANNER_H
#define ENVYC_SCANNER_H

#include "compiler.h"

enum e_token_type
{
  TokNew, TokMove, TokInc, TokCout, TokIntLit
};

typedef struct
{
  char repr;
  enum e_token_type type;
} e_token_t;

e_token_t *scan_source(e_cc_t *e);

#endif // ENVYC_SCANNER_H