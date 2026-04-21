#ifndef E_C_SCANNERTYPEDEFS_H
#define E_C_SCANNERTYPEDEFS_H

#include <vector>

enum class Token
{
  New,
  Move,
  Out,
  Literal,
};

typedef struct {
  char repr;
  Token type;
} TokenPair;

typedef std::vector<TokenPair> ScannedLine;
typedef std::vector<ScannedLine> ScannedLines;

#endif // E_C_SCANNERTYPEDEFS_H
