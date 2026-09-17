#pragma once

#include "xsv_error.hpp"
#include "xsv_file.hpp"
#include "xsv_validation_error_type.hpp"
#include "xsv_parser_error_type.hpp"
#include <cstddef>
#include <expected>
#include <filesystem>
#include <variant>

namespace Xsv {
using ParseError = std::variant<ParserError, ValidationError>;

class XsvParser {
public:
  XsvParser(std::string path_to_xsv_file, char separator);
  
  std::expected<XsvFile, ParseError> parse();

private:
  std::size_t m_columns = 0;
  std::filesystem::path m_path_to_xsv_file;
  char m_value_separator;
};
} // namespace Xsv
