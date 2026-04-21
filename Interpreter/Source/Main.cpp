#include <cstdio>
#include <fstream>

#ifdef _WIN32
#include <getopt.h>
#else
#include <unistd.h>
#endif

#include "Compiler.h"

// https://stackoverflow.com/a/13035743
static auto read_file(const std::string filename) -> std::string
{
  std::ifstream file(filename);
  std::string str;
  std::string file_contents;
  while (std::getline(file, str))
  {
    file_contents += str;
    file_contents.push_back('\n');
  }
  return file_contents;
}

auto main(int argc, char *argv[]) -> int
{
  if (argc < 2)
  {
    std::fprintf(stderr, "Usage: %s <filename>.envy\n", argv[0]);
    return -1;
  }

  EnvyCompilerOptions e = {
    .filename = argv[1],
    .source = read_file(argv[1]),
    .output_filename = "a.nvo"
  };

  EnvyCompiler compiler(&e);

  return compiler.StartCompilation();
}
