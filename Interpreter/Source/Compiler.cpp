#include <cstdio>

#include "Compiler.h"
#include "Scanner.h"

EnvyCompiler::EnvyCompiler(EnvyCompilerOptions *e)
{
  filename = e->filename;
  output_filename = e->output_filename;
  source = e->source;
}

auto EnvyCompiler::StartCompilation() -> int
{
  Scanner scanner(this->filename, this->source);
  ScannedLines scanned_lines = scanner.ScanTokens();

  for (int line_count = 0; line_count < scanned_lines.size(); line_count += 1)
  {
    std::printf("Line %d: ", line_count + 1);
    for (int token_count = 0; token_count < scanned_lines[line_count].size(); token_count += 1)
    {
      char c = scanned_lines[line_count][token_count].repr;
      Token t = scanned_lines[line_count][token_count].type;
      std::printf("TokenPair { .repr = %c, .type = %d }\n", c, t);
    }
  }
  return 0;
}
