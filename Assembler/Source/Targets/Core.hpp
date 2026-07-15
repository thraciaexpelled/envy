#ifndef E_A_S_T_CORE_H
#define E_A_S_T_CORE_H

#include <fstream>

// TODO: ALWAYS add more when possible
enum class AssemblyArchitecture
{
  x86_64,
  aarch64,
};

enum class AsssemblyPlatform
{
  Linux,
  Windows,
  XNU,
};

enum class AssemblerBackends
{
  NASM,
  FASM,
  GAS,
};

enum class AssemblySyntaxType
{
  Intel,
  ATNT,
};

struct TargetOptions
{
  AssemblyArchitecture architecture;
  AsssemblyPlatform platform;
  AssemblerBackends backend;
  AssemblySyntaxType syntax_type;
};

using TargetOptions = struct TargetOptions;

auto StringToTarget(std::string target) -> TargetOptions;

class Target
{
  private:
    AssemblyArchitecture architecture;
    AsssemblyPlatform platform;
    AssemblerBackends backend;
    AssemblySyntaxType syntax_type;
  public:
    Target(TargetOptions *t);
    auto WriteAssembly(std::ofstream file_stream, std::string assembly) -> int;
};

#endif // E_A_S_T_CORE_H