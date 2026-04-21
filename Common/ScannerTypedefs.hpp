#ifndef E_C_SCANNERTYPEDEFS_H
#define E_C_SCANNERTYPEDEFS_H

#include <cereal/archives/binary.hpp>
#include <cereal/types/vector.hpp>

#include <vector>

enum class Token
{
  New,
  Move,
  Out,
  Literal,
};

struct TokenPair
{
  char repr;
  Token type;

  template <class Archive>
  void serialize(Archive& ar)
  {
    ar(repr, type);
  }
};

using ScannedLine = std::vector<TokenPair>;
using ScannedLines = std::vector<ScannedLine>;

#endif // E_C_SCANNERTYPEDEFS_H
