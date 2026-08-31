#pragma once

#include "xsv_error.hpp"
namespace Xsv {
enum class FileErrorType { IndexTooLarge, RowsNull };

constexpr const char *to_string(FileErrorType type) {
  switch (type) {
  case FileErrorType::IndexTooLarge:
    return "IndexTooLarge";
  case FileErrorType::RowsNull:
    return "RowsNull";
  default:
    return "Unknown FileError";
  }
}

using FileError = XsvError<FileErrorType>;
} // namespace Xsv
