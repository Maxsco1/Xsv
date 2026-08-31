#include "xsv_parser.hpp"
#include "trim.hpp"
#include "xsv_error.hpp"
#include "xsv_field_validator.hpp"
#include "xsv_parser_error_type.hpp"
#include <cstddef>
#include <cstdio>
#include <expected>
#include <fstream>
#include <istream>
#include <string>
#include <utility>
#include <vector>

bool isLineSeparator(const std::string &str) {
  return str == "\n" || str == "\r\n";
}

std::string generateLookaheadString(char lookahead_1, char lookahead_2) {
  if (lookahead_1 == EOF) {
    return "";
  }

  std::string lookahead_str;
  lookahead_str += lookahead_str;

  if (lookahead_2 != EOF) {
    lookahead_str += lookahead_2;
  }

  return lookahead_str;
}

// Assumes correctly (RFC 4180) escaped strings when nested in quoted ones.
// If _is_ contains "abc"\r\n"def" (two records), and you meant "abc""\r\n""def"
// (one record), you're out of luck and will get a seemingly wrong error.
// There's no way for the parser to infer this intent.
bool myGetLine(std::istream &is, std::string &str) {
  bool within_quotes = false;

  while (is >> str) {
    char curr_char = str[-1];
    char lookahead_1 = is.peek();
    is.seekg(1, is.cur);
    char lookahead_2 = is.peek();
    is.seekg(-1, is.cur);

    if (curr_char == '"' && lookahead_1 != '"') {
      within_quotes = !within_quotes;
    }

    if (!within_quotes) {
      if (isLineSeparator(generateLookaheadString(lookahead_1, lookahead_2))) {
        return true;
      }
    }
  }

  return false;
}

std::vector<std::string> readLinesFromFile(const std::filesystem::path &path) {
  std::vector<std::string> lines;
  std::string line;
  std::ifstream file(path);

  for (std::string line; myGetLine(file, line);) {
    lines.emplace_back(line);
  }

  return lines;
}

std::vector<std::string> splitLine(std::string &line, char separator) {
  std::vector<std::string> row;
  std::string rowValue;

  for (auto &ch : line) {
    if (ch == separator) {
      row.emplace_back(rowValue);
      rowValue.clear();
      continue;
    }

    rowValue += ch;
  }

  row.emplace_back(rowValue); // Last field in record won't end with separator
  return row;
}

namespace Xsv {
template <typename E> std::expected<XsvFile, XsvError<E>> XsvParser::parse() {
  if (m_path_to_xsv_file.empty()) {
    return std::unexpected(ParserError(ParserErrorType::InitializationError,
                                       "Empty path passed to the parser."));
  }

  const std::vector<std::string> lines = readLinesFromFile(m_path_to_xsv_file);
  std::vector<std::vector<std::string>> split_lines;

  std::size_t i = 0;
  for (auto line : lines) {
    auto split_line = splitLine(line, m_value_separator);
    std::size_t len_split = split_line.size();

    if (i == 0) {
      m_columns = len_split;
    }

    if (len_split != m_columns) {
      return std::unexpected(ParserError(
          ParserErrorType::ColumnMismatchError,
          std::format("Expected {} columns, found {}.", m_columns, len_split),
          std::make_pair(i, 0)));
    }

    std::vector<std::string> tmp;
    for (auto &field : split_line) {
      trim(field);
      auto maybeField = FieldValidator::validateField(field, i);

      if (!maybeField.has_value()) {
        return maybeField.error();
      }

      tmp.emplace_back(field);
    }

    split_lines.emplace_back(tmp);
    i++;
  }

  return XsvFile(m_path_to_xsv_file, split_lines);
}
} // namespace Xsv
