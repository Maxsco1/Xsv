#pragma once

#include "xsv_error.hpp"
#include "xsv_file.hpp"
#include <cstddef>
#include <expected>
#include <filesystem>
namespace Xsv {

class XsvParser {
public:
  XsvParser(std::filesystem::path path_to_xsv_file, char separator)
      : m_path_to_xsv_file(path_to_xsv_file), m_value_separator(separator) {}

  template <typename E> std::expected<XsvFile, XsvError<E>> parse();

private:
  std::size_t m_columns = 0;
  std::filesystem::path m_path_to_xsv_file;
  char m_value_separator;
};
} // namespace Xsv
