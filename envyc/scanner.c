#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_DS_IMPLEMENTATION
#include "thirdparty/stb_ds.h"

#include "compiler.h"
#include "scanner.h"

typedef struct
{
  char *source;
  int lines_read, lines_skipped;
  int current_position, skipped_characters;
} e_scanner_t;

static char next_token(e_scanner_t *this)
{
  return this->source[this->current_position++];
}

e_token_t *scan_source(e_cc_t *e)
{
  e_token_t *collected_tokens = NULL;
  e_scanner_t scanner = {
      .source = e->source,
      .lines_read = 1,
      .lines_skipped = 0,
      .current_position = 0,
      .skipped_characters = 0,
  };

  while (scanner.current_position < strlen(scanner.source))
  {
    char current_token = next_token(&scanner);
    switch (current_token)
    {
      case '\n':
        scanner.lines_read += 1;
        scanner.skipped_characters += 1;
        break;

      case ' ':
        scanner.skipped_characters += 1;
        break;

      case '!':
        arrput(collected_tokens, ((e_token_t){.repr = current_token, .type = TokNew}));
        break;

      case '>':
        arrput(collected_tokens, ((e_token_t){.repr = current_token, .type = TokMove}));
        break;

      case '+':
        arrput(collected_tokens, ((e_token_t){.repr = current_token, .type = TokInc}));
        break;

      case '.':
        arrput(collected_tokens, ((e_token_t){.repr = current_token, .type = TokCout}));
        break;

      default:
        if (isdigit(current_token))
        {
          arrput(collected_tokens, ((e_token_t){.repr = current_token, .type = TokIntLit}));
          break;
        }
        else
        {
          fprintf(stderr, "<source>:%d:%d ~ '%c' invalid instruction or rvalue\n", scanner.lines_read, scanner.current_position, current_token);
          exit(-1);
        }
    }
  }

  return collected_tokens;
}
