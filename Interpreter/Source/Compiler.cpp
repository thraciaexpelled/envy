#include <cereal/archives/json.hpp>
#include <cereal/types/vector.hpp>

#include <cstdio>
#include <fstream>

#include "Compiler.hpp"
#include "Scanner.hpp"

EnvyCompiler::EnvyCompiler(EnvyCompilerOptions *e)
{
  filename = e->filename;
  output_filename = e->output_filename.empty() ? "a.nvo" : e->output_filename;
  source = e->source;
}

auto EnvyCompiler::StartCompilation() -> int
{
  Scanner scanner(this->filename, this->source);
  ScannedLines scanned_lines = scanner.ScanTokens();

  if (scanned_lines.empty())
  {
    std::fprintf(stderr, "Error: compilation failed because %s could not be scanned.\n", this->filename.c_str());
    return -1;
  }

  std::fprintf(stderr, "Serializing scanner output to %s.\n", this->output_filename.c_str());

  // TODO: get error message and print it
  {
    std::ofstream output_stream(this->output_filename, std::ios::binary);
    if (!output_stream.is_open())
    {
      std::fprintf(stderr, "Error: cannot open %s for writing\n", this->output_filename.c_str());
      return -1;
    }

    cereal::BinaryOutputArchive archiveOutput(output_stream);
    archiveOutput(scanned_lines);
  }

  return 0;
}
