#include <cstdio>
#include <fstream>
#include <vector>

#ifdef _WIN32
#include <getopt.h>
#else
#include <unistd.h>
#endif

#include <Common/Version.hpp>

#include "Compiler.hpp"


static auto help(char *prog) -> void
{
  std::fprintf(stderr, "Envy %s ~ human-readable bytecode experiment\n", ENVY_VERSION);
  std::fprintf(stderr, "Usage: %s [options] <filename>.envy\n", prog);
  std::fprintf(stderr, "  All available options for %s:\n", prog);
  std::fprintf(stderr, "    -h                Shows this message\n");
  std::fprintf(stderr, "    -o <filename>     Name for output file (default: a.nvo)\n\n");
  std::fprintf(stderr, "Copyright (c) 2026 The Envy Project, all rights reserved\n");
  std::fprintf(stderr, "Any inquiries go to the Codeberg page.\n");
}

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
    help(argv[0]);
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
  while ((c = getopt(argc, argv, "ho:")) != -1)
  {
    switch (c)
    {
      case 'h': { help(argv[0]); return 0; }
      case 'o': { e.output_filename = optarg; break; }
      default: { help(argv[0]); return -1; }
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
