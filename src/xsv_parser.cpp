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
#include <variant>
#include <iostream>

bool isLineSeparator(const std::string &str) {
  return str == "\r\n" || str.ends_with('\n') || str.ends_with(EOF);
}

// Assumes correctly (RFC 4180) escaped strings when nested in quoted ones.
// If _is_ contains "abc"\r\n"def" (two records), and you meant "abc""\r\n""def"
// (one record), you're out of luck and will get a seemingly wrong error.
// There's no way for the parser to infer this intent.
bool myGetLine(std::istream &is, std::string &str) {
  bool within_quotes = false;
  char curr_char = 0;

  while (is.get(curr_char)) {
    str.push_back(curr_char);
    char lookahead = is.peek();

    if (curr_char == '"') {
      if (within_quotes && lookahead == '"') {
        is.get(curr_char);
        str.push_back(curr_char);
      } else {
        within_quotes = !within_quotes;
      }
    }
    
    if (!within_quotes) {
      std::string curr_and_lookahead = {curr_char, lookahead};

      if (isLineSeparator(curr_and_lookahead)) {
        if (curr_and_lookahead == "\r\n") { // \r will have been pushed to str
          str.erase(str.size() - 1);
        }

        is.get();
          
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
    line.clear();
  }

  return lines;
}

std::vector<std::string> splitLine(std::string &line, char separator) {
  std::vector<std::string> row;
  std::string rowValue;
  bool within_quotes = false;

  for (std::size_t i = 0; i < line.size(); i++) {
    auto ch = line[i];
    auto lookahead = line[i + 1];

    if (ch == '"') {
      if (within_quotes && lookahead == '"') {
        rowValue += ch;
        continue;
      } else {
        within_quotes = !within_quotes;
      }
    }

    if (ch == separator && !within_quotes) {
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
XsvParser::XsvParser(std::string path_to_xsv_file, char separator) {
  trim(path_to_xsv_file);
  m_path_to_xsv_file = std::move(path_to_xsv_file);
  m_value_separator = separator;
}

std::expected<XsvFile, ParseError> XsvParser::parse() {
  if (m_path_to_xsv_file.empty()) {
    return std::unexpected(ParseError{
        ParserError(ParserErrorType::InitializationError,
                                       "Empty path passed to the parser.")});
  }

  if (!std::filesystem::exists(m_path_to_xsv_file)) {
    return std::unexpected(ParseError{
        ParserError(ParserErrorType::InitializationError,
                                       std::format("Path to nonexistent file passed to the parser: \"{}\"", m_path_to_xsv_file.c_str()))});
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
      return std::unexpected(ParseError(ParserError(
          ParserErrorType::ColumnMismatchError,
          std::format("Expected {} column(s), found {}.", m_columns, len_split),
          std::make_pair(i, 0))));
    }

    std::vector<std::string> tmp;
    for (auto &field : split_line) {
      trim(field);
      auto maybeField = FieldValidator::validateField(field, i);

      if (!maybeField.has_value()) {
        return std::unexpected(ParseError{std::move(maybeField.error())});
      }

      tmp.emplace_back(field);
    }

    split_lines.emplace_back(tmp);
    i++;
  }

  return XsvFile(m_path_to_xsv_file, split_lines);
}
} // namespace Xsv
