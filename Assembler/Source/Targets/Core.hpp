#ifndef E_A_S_T_CORE_H
#define E_A_S_T_CORE_H

#include <fstream>
#include <map>
#include <string>

// TODO: ALWAYS add more when possible
enum class AssemblyArchitecture
{
  x86_64,
  aarch64,
};
static std::map<AssemblyArchitecture, std::string> AA_SemanticValues =
  {
    {AssemblyArchitecture::x86_64,  "x86_64"},
    {AssemblyArchitecture::aarch64, "aarch64"},
  };

// TODO: add implementation for more platforms
// god, nim has such a nice way to do this but nim just sucks outright honestly..
enum class AsssemblyPlatform
{
  Linux,
  Windows,
  XNU,
};
static std::map<AsssemblyPlatform, std::string> AP_SemanticValues =
  {
    {AsssemblyPlatform::Linux,    "Linux"},
    {AsssemblyPlatform::Windows,  "Windows"},
    {AsssemblyPlatform::XNU,      "XNU (macOS)"},
  };

// NOTE: DON'T (and i cannot stress this enough, DON'T) add support for any msvc bullshit
enum class AssemblerBackends
{
  NASM,
  FASM,
  GAS,
};
static std::map<AssemblerBackends, std::string> AB_SemanticValues =
  {
    {AssemblerBackends::NASM, "NASM (Netwide Assember)"},
    {AssemblerBackends::FASM, "FASM (Flat Assembler)"},
    {AssemblerBackends::GAS,  "GAS (GNU Assembler)"}, // i wonder why we don't call it GASM..
  };

enum class AssemblySyntaxType
{
  Intel,
  ATNT,
};
static std::map<AssemblySyntaxType, std::string> AST_SemanticValues =
  {
    {AssemblySyntaxType::Intel, "Intel"},
    {AssemblySyntaxType::ATNT,  "AT&T"},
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