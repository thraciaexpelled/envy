#ifndef E_A_S_ASSEMBLER_H
#define E_A_S_ASSEMBLER_H

#include <string>

#include <Common/ScannerTypedefs.hpp>

struct AssemblerOptions
{
  std::string input_filename, output_filename, target;
};

using AssemblerOptions = struct AssemblerOptions;

class Assembler
{
  private:
    std::string input;
    std::string output;
    std::string target;
    ScannedLines output_scan;
  public:
    Assembler(AssemblerOptions *a);
    auto StartAssembly() -> int;
};

#endif // E_A_S_ASSEMBLER_H
