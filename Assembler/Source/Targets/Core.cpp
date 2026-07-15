#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <format>
#include <string>
#include <vector>

#include "Core.hpp"

#include <Common/ExitCodes.hpp>

template <typename R, typename V, typename E>
struct Result
{
  R result;
  V semantic_value;
  E error;
};


// Source - https://stackoverflow.com/a/14266139
// Posted by Vincenzo Pii, modified by community. See post 'Timeline' for change history
// Retrieved 2026-07-15, License - CC BY-SA 4.0
static auto split(std::string s, const std::string& delimiter) -> std::vector<std::string>
{
  std::vector<std::string> tokens;
  size_t pos = 0;
  std::string token;
  while ((pos = s.find(delimiter)) != std::string::npos)
  {
    token = s.substr(0, pos);
    tokens.push_back(token);
    s.erase(0, pos + delimiter.length());
  }
  tokens.push_back(s);

  return tokens;
}

// TODO: use preprocessor tricks to make codebase look less repetitive
using CPUArch = Result<AssemblyArchitecture, std::string, std::string>;
static auto getCPUArchitectureFromString(std::string s) -> CPUArch
{
  for (const auto &[arch_enum, arch_str] : AA_SemanticValues)
  {
    if (s == arch_str)
    {
      return CPUArch { arch_enum, arch_str, "" };
    }
  }
  return CPUArch {
    .result = AssemblyArchitecture{}, 
    .semantic_value = "", 
    .error = std::format("{} is not a valid CPU architecture or is not supported by envy", s)
  };
}

using Platform = Result<AsssemblyPlatform, std::string, std::string>;
static auto getPlatformFromString(std::string s) -> Platform
{
  for (const auto &[platform_enum, platform_str] : AP_SemanticValues)
  {
    if (s == platform_str)
    {
      return Platform { platform_enum, platform_str, "" };
    }
  }
  return Platform {
    .result = AsssemblyPlatform{},
    .semantic_value = "",
    .error = std::format("Envy cannot compile for {}", s)
  };
}

using Backend = Result<AssemblerBackends, std::string, std::string>;
static auto getBackendFromString(std::string s) -> Backend
{
  for (const auto &[backend_enum, backend_str] : AB_SemanticValues)
  {
    if (s == backend_str)
    {
      return Backend { backend_enum, backend_str, "" };
    }
  }
  return Backend {
    .result = AssemblerBackends{},
    .semantic_value = "",
    .error = [s](){
      if (s == "masm")
      {
        return std::string("hi billy");
      }
      return std::format("{} is not supported as a backend for envy", s);
    }()
  };
}

// parses target into a valid TargetOptions for use internally
auto StringToTarget(std::string target) -> TargetOptions
{
  TargetOptions t;
  std::vector<std::string> triples = split(target, "-");

  if (triples.size() > 3 || triples.size() < 3)
  {
    std::fprintf(stderr, "Error: target %s is malformed or missing information\n", target.c_str());
    std::exit(EnvyMalformedTargetTriple);
  }

  // if triples weren't exactly triples this would've been such a mind fuck
  for (auto &item : triples)
  {
    CPUArch arch = getCPUArchitectureFromString(item);
    if (arch.error.empty())
    {
      t.architecture = arch.result;
    } 
    else 
    {
      std::fprintf(stderr, "Error: %s\n", arch.error.c_str());
      std::exit(EnvyMalformedTargetTriple);
    }

    Platform platform = getPlatformFromString(item);
    if (platform.error.empty())
    {
      t.platform = platform.result; 
    }
    else
    {
      std::fprintf(stderr, "Error: %s\n", platform.error.c_str());
      std::exit(EnvyMalformedTargetTriple);
    }


  }
}