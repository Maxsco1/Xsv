#pragma once

#include "xsv_error.hpp"
#include "xsv_file_error_type.hpp"
#include <cstddef>
#include <expected>
#include <filesystem>
#include <string>
#include <vector>

namespace Xsv {
class XsvFile {
public:
  XsvFile(std::filesystem::path path_to_xsv_file,
          std::vector<std::vector<std::string>> rows);

  std::size_t getRowCount() const;
  std::size_t getColumnCount() const;
  std::expected<std::vector<std::string>, XsvError<FileErrorType>>
  getColumn(std::size_t which) const;
  std::expected<std::vector<std::vector<std::string>>, XsvError<FileErrorType>>
  getColumns() const;

  friend bool operator==(const XsvFile& file1, const XsvFile& file2);

private:
  std::filesystem::path m_path_to_xsv_file;
  std::size_t m_row_count;
  std::size_t m_column_count;
  std::vector<std::vector<std::string>> m_rows;
};
} // namespace Xsv
