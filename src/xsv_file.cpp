#include "xsv_file.hpp"
#include "xsv_file_error_type.hpp"
#include <expected>
#include <utility>
#include <vector>

namespace Xsv {
XsvFile::XsvFile(std::filesystem::path path_to_xsv_file,
                 std::vector<std::vector<std::string>> rows) {
  m_path_to_xsv_file = std::move(path_to_xsv_file);
  m_row_count = rows.size();
  m_column_count = m_row_count > 0 ? rows.at(0).size() : 0;
  m_rows = std::move(rows);
}

std::size_t XsvFile::getRowCount() const { return m_row_count; }

std::size_t XsvFile::getColumnCount() const { return m_column_count; }

std::expected<std::vector<std::string>, FileError>
XsvFile::getColumn(std::size_t which) const {
  if (which >= m_column_count) {
    return std::unexpected(
        FileError(FileErrorType::IndexTooLarge,
                  std::format("Index too large. Max is {}", m_column_count),
                  std::make_pair(0, which)));
  }

  std::vector<std::string> column;

  for (size_t i = 0; i < m_row_count; i++) {
    column.push_back(m_rows[i][which]);
  }

  return column;
}

std::expected<std::vector<std::vector<std::string>>, FileError>
XsvFile::getColumns() const {
  std::vector<std::vector<std::string>> columns;

  for (size_t i = 0; i < m_column_count; i++) {
    std::expected<std::vector<std::string>, FileError> maybeColumn =
        getColumn(i);

    if (!maybeColumn.has_value()) {
      return std::unexpected(maybeColumn.error());
    }

    columns.push_back(maybeColumn.value());
  }

  return columns;
}

bool operator==(const XsvFile& file1, const XsvFile& file2) {
  return file1.m_path_to_xsv_file == file2.m_path_to_xsv_file && file1.m_row_count == file2.m_row_count && file1.m_column_count == file2.m_column_count;
}
} // namespace Xsv
