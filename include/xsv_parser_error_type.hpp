#pragma once

#include "xsv_error.hpp"
namespace Xsv {
enum class ParserErrorType {
  InitializationError,
  ColumnMismatchError,
  QuotingError
};

constexpr const char *to_string(ParserErrorType type) {
  switch (type) {
  case ParserErrorType::InitializationError:
    return "InitializationError";
  case ParserErrorType::ColumnMismatchError:
    return "ColumnMismatchError";
  case ParserErrorType::QuotingError:
    return "QuotingError";
  default:
    return "Unknown ParserError";
  }
}

using ParserError = XsvError<ParserErrorType>;
} // namespace Xsv
