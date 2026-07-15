#include <cereal/archives/json.hpp>
#include <cereal/types/vector.hpp>

#include <cstdio>
#include <fstream>

#include "Assembler.hpp"
#include "Common/ScannerTypedefs.hpp"

Assembler::Assembler(AssemblerOptions *a)
{
  input = a->input_filename;
  output = a->output_filename.empty() ? "a.nvo" : a->output_filename;
  target = a->target;

  std::fprintf(stderr, "Deserializing %s...\n", input.c_str());
  {
    std::ifstream deserialized_data(input, std::ios::binary);
    if (!deserialized_data.is_open())
    {
      std::fprintf(stderr, "Error: Deserialization failed\n");
      std::exit(-1);
    }

    cereal::BinaryInputArchive archiveInput(deserialized_data);
    archiveInput(output_scan);
  }
}

auto Assembler::StartAssembly() -> int
{
  std::printf("Assembling:      %s\n", this->input.c_str());
  std::printf("Assembly target: %s\n\n", this->target.c_str());

  ScannedLines scanned_lines = this->output_scan;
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
