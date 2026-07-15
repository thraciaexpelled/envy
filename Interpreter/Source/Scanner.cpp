#include <cassert>
#include <cctype>
#include <cstdio>
#include <cstring>

#include <string>
#include <vector>

#include "Scanner.hpp"

// https://stackoverflow.com/a/14266139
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

Scanner::Scanner(std::string _filename, std::string _source)
{
  filename = _filename;
  source = _source;
  lines_read = 1;
  characters_skipped = 0;
  current_position = 0;
}

// TODO: add support for more tokens
auto Scanner::ScanTokens() -> ScannedLines
{
  assert(!this->source.empty());
  std::fprintf(stderr, "Starting analysis for: %s\n", filename.c_str());

  ScannedLines scanned_lines;
  for (const auto &line : split(source, "\n"))
  {
    while (this->current_position < line.length())
    {
      char next_token = line[current_position++];
      ScannedLine current_scanned_line;
      switch (next_token)
      {
        case ' ':
          this->characters_skipped += 1;
          break;

        case '\r':
          this->characters_skipped += 1;
          break;

        case '>':
          current_scanned_line.push_back((TokenPair){.repr = next_token, .type = Token::Move});
          scanned_lines.push_back(current_scanned_line);
          break;
        case '+':
          current_scanned_line.push_back((TokenPair){.repr = next_token, .type = Token::New});
          scanned_lines.push_back(current_scanned_line);
          break;
        case '.':
          current_scanned_line.push_back((TokenPair){.repr = next_token, .type = Token::Out});
          scanned_lines.push_back(current_scanned_line);
          break;
        default:
          if (std::isdigit(next_token))
          {
            current_scanned_line.push_back((TokenPair){.repr = next_token, .type = Token::Literal});
            scanned_lines.push_back(current_scanned_line);
            break;
          } else
          {
            std::fprintf(stderr, "%s:%zu:%zu ~ '%c' is unexpected\n", this->filename.c_str(), this->lines_read, this->current_position, next_token);
            exit(-1);
          }
      }
    }
    this->current_position = 0; // Reset current_position for the next line
    this->lines_read += 1;
  }
  return scanned_lines;
}
