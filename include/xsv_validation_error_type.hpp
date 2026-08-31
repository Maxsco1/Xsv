#pragma once

#include "xsv_error.hpp"
namespace Xsv {
enum class ValidationErrorType {
  UnclosedQuotedField,
  QuoteEscapeInvalid,
  QuoteEscapeInNonQuotedField
};

constexpr const char *to_string(ValidationErrorType type) {
  switch (type) {
  case ValidationErrorType::UnclosedQuotedField:
    return "UnclosedQuotedField";
  case ValidationErrorType::QuoteEscapeInvalid:
    return "QuoteEscapeInvalid";
  case ValidationErrorType::QuoteEscapeInNonQuotedField:
    return "QuoteEscapeInNonQuotedField";
  default:
    return "Unknown ValidationError";
  }
}

using ValidationError = XsvError<ValidationErrorType>;
} // namespace Xsv
