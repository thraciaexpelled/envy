#ifndef E_I_S_SCANNER_H
#define E_I_S_SCANNER_H

#include <string>

#include <Common/ScannerTypedefs.hpp>

// ScannedLine[n].repr
// ScannedLines[line][token].repr

class Scanner
{
  private:
    std::string filename;
    std::string source;
    size_t lines_read, characters_skipped;
    size_t current_position;
    auto getNextToken() -> char;
    auto analyzeLine() -> ScannedLine;
  public:
    Scanner(std::string _filename, std::string _source);
    auto ScanTokens() -> ScannedLines;
};

#endif // E_I_S_SCANNER_H
