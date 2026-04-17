#include <stdio.h>
#include <string.h>

#include "compiler.h"

static char *read_file(const char *file_path)
{
  FILE *file_pointer = fopen(file_path, "r");
  if (file_pointer == NULL)
  {
    perror(file_path);
    return NULL;
  }

  static char temporary_buffer[16384];
  static char file_contents[16384];
  while (fgets(temporary_buffer, sizeof(temporary_buffer), file_pointer))
  {
    strcat(file_contents, temporary_buffer);
  }

  fclose(file_pointer);
  return file_contents;
}

int main(int argc, char **argv)
{
  if (argc < 2)
  {
    fprintf(stderr, "usage: %s <filename>.envy\n", argv[0]);
    return -1;
  }

  e_cc_t core = {
    .source = read_file(argv[1]),
    .output_filename = "a.nvo"
  };

  return start_compiling(&core);
}