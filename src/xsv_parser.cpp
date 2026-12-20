#include "xsv_parser.hpp"
#include "trim.hpp"
#include "xsv_field_validator.hpp"
#include "xsv_parser_error_type.hpp"
#include "xsv_record.hpp"
#include <cstddef>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <istream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace {
// Assumes correctly (RFC 4180) escaped strings when nested in quoted ones.
// If _is_ contains "abc"\r\n"def" (two records), and you meant "abc""\r\n""def"
// (one record), you're out of luck and will get a seemingly wrong error.
// There's no way for the parser to infer this intent.
std::optional<Xsv::XsvRecord> readRecord(std::istream &is, char separator) {
  if (is.peek() == std::istream::traits_type::eof()) {
    return std::nullopt;
  }

  std::vector<std::string> fields(1);
  bool within_quotes = false;

  for (char ch; is.get(ch);) {
    if (ch == '"') {
      within_quotes = !within_quotes;
    }

    if (!within_quotes && ch == '\n') {
      break;
    }

    if (!within_quotes && ch == separator) {
      fields.emplace_back(); // Default constructs new element at end
    } else {
      fields.back() += ch;
    }
  }

  for (auto &field : fields) {
    Xsv::trim(field);
  }

  return Xsv::XsvRecord(std::move(fields));
}
} // namespace

namespace Xsv {
XsvParser::XsvParser(std::string path_to_xsv_file, char separator) {
  trim(path_to_xsv_file);
  m_path_to_xsv_file = std::move(path_to_xsv_file);
  m_value_separator = separator;
}

std::expected<XsvFile, ParseError> XsvParser::parse() {
  if (m_path_to_xsv_file.empty()) {
    return std::unexpected(
        ParseError{ParserError(ParserErrorType::InitializationError,
                               "Empty path passed to the parser.")});
  }

  if (!std::filesystem::exists(m_path_to_xsv_file)) {
    return std::unexpected(ParseError{ParserError(
        ParserErrorType::InitializationError,
        std::format("Path to nonexistent file passed to the parser: \"{}\"",
                    m_path_to_xsv_file.c_str()))});
  }

  std::ifstream file(m_path_to_xsv_file);
  std::vector<XsvRecord> records;

  while (auto record = readRecord(file, m_value_separator)) {
    if (record->isBlank()) {
      continue;
    }

    const std::size_t record_index = records.size();

    if (record_index == 0) {
      m_columns = record->size();
    }

    if (record->size() != m_columns) {
      return std::unexpected(
          ParseError(ParserError(ParserErrorType::ColumnMismatchError,
                                 std::format("Expected {} column(s), found {}.",
                                             m_columns, record->size()),
                                 std::make_pair(record_index, 0))));
    }

    for (const auto &field : *record) {
      auto maybeField = FieldValidator::validateField(field, record_index);

      if (!maybeField.has_value()) {
        return std::unexpected(ParseError{std::move(maybeField.error())});
      }
    }

    records.emplace_back(std::move(*record));
  }

  return XsvFile(m_path_to_xsv_file, std::move(records));
}
} // namespace Xsv
