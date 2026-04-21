#include <cstdio>
#include <fstream>
#include <vector>

#ifdef _WIN32
#include <getopt.h>
#else
#include <unistd.h>
#endif

#include "Compiler.hpp"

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


  /*
  EnvyCompilerOptions e = {
    .filename = argv[1],
    .source = read_file(argv[1]),
    .output_filename = "a.nvo"
  };
  */

  EnvyCompilerOptions e;
  int c;
  while ((c = getopt(argc, argv, "o:")) != -1)
  {
    switch (c)
    {
      case 'o':
        e.output_filename = optarg;
        break;
      default:
        return -1;
    }
  }


  char *input_file;
  for (int i = optind; i < argc; i += 1)
  {
    std::vector<std::string> files;
    files.push_back(argv[i]);
    input_file = (char*)files[0].c_str();
  }

  e.filename = input_file;
  e.source = read_file(input_file);

  EnvyCompiler compiler(&e);

  return compiler.StartCompilation();
}
