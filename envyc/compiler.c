#include <stdio.h>

#include "thirdparty/stb_ds.h"

#include "compiler.h"
#include "scanner.h"

int start_compiling(e_cc_t *e)
{
  e_token_t *tokens = scan_source(e);
  for (int i = 0; i < arrlen(tokens); ++i)
  {
    printf("%d. tokens[%d]->repr = %c, tokens[%d]->type = %d\n", i, i, tokens[i].repr, i, tokens[i].type);
  }
  return 0;
}
