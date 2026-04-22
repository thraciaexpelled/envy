#include <cstdio>

#ifdef _WIN32
#include <getopt.h>
#else
#include <unistd.h>
#endif

#include <Common/Version.hpp>

#include "Assembler.hpp"

static auto help(char *prog) -> void
{
  std::fprintf(stderr, "Envy %s ~ human-readable bytecode experiment\n", ENVY_VERSION);
  std::fprintf(stderr, "Usage: %s [options] <filename>.nvo\n", prog);
  std::fprintf(stderr, "  All available options for %s:\n", prog);
  std::fprintf(stderr, "    -h                Shows this message\n");
  std::fprintf(stderr, "    -o <filename>     Name for output file (default: a.<binfmt>)\n");
  std::fprintf(stderr, "    -t <target_name>  Target platform to compile for (default: x86_64-linux-fasm)\n\n");
  std::fprintf(stderr, "Copyright (c) 2026 The Envy Project, all rights reserved\n");
  std::fprintf(stderr, "Any inquiries go to the Codeberg page.\n");
}

auto main(int argc, char *argv[]) -> int
{
  if (argc < 2)
  {
    help(argv[0]);
    return -1;
  }

  AssemblerOptions a;
  int c;
  while ((c = getopt(argc, argv, "ho:t:")) != -1)
  {
    switch (c)
    {
      case 'h': { help(argv[0]); return 0; }
      case 'o': { a.output_filename = std::string(optarg); break; }
      case 't': { a.target = std::string(optarg); break; }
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

  a.input_filename = std::string(input_file);
  a.target = "x86_64-linux-fasm";

  Assembler assembler(&a);
  return assembler.StartAssembly();
}
