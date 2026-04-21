#ifndef E_I_S_COMPILER_H
#define E_I_S_COMPILER_H

#include <string>

typedef struct {
  std::string filename;
  std::string source;
  std::string output_filename;  // TODO(!): implement cli parser or use getopt to get output filename
} EnvyCompilerOptions;

class EnvyCompiler
{
  private:
    std::string filename, output_filename;
    std::string source;
  public:
    EnvyCompiler(EnvyCompilerOptions *e);
    auto StartCompilation() -> int;
};

#endif // E_I_S_COMPILER_H
