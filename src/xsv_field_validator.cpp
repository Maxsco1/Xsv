#include "xsv_field_validator.hpp"
#include "xsv_validation_error_type.hpp"
#include <cstddef>
#include <expected>
#include <string>
#include <utility>

namespace {
std::unexpected<Xsv::ValidationError> makeError(Xsv::ValidationErrorType type,
                                                std::string message,
                                                std::size_t line_no,
                                                std::size_t column) {
  return std::unexpected(Xsv::ValidationError(
      type, std::move(message), std::make_pair(line_no, column)));
}
} // namespace

namespace Xsv {
std::expected<void, ValidationError>
FieldValidator::validateField(const std::string &field, std::size_t line_no) {
  const bool starts_with_quote = field.starts_with('"');
  const bool ends_with_quote = field.ends_with('"');

  if (starts_with_quote != ends_with_quote || field == "\"") {
    return makeError(ValidationErrorType::UnclosedQuotedField,
                     "Quoted field closed incorrectly.", line_no,
                     starts_with_quote ? 0 : field.size() - 1);
  }

  if (!starts_with_quote) {
    const std::size_t quote = field.find('"');

    if (quote != std::string::npos) {
      return makeError(
          ValidationErrorType::QuoteEscapeInNonQuotedField,
          "Only quoted fields may have quote-escaped strings in them.", line_no,
          quote);
    }

    return {};
  }

  // Between the surrounding quotes, quotes may only appear as "" pairs.
  const std::size_t closing_quote = field.size() - 1;

  for (std::size_t i = field.find('"', 1); i < closing_quote;
       i = field.find('"', i + 2)) {
    if (i + 1 == closing_quote || field[i + 1] != '"') {
      return makeError(ValidationErrorType::QuoteEscapeInvalid,
                       "Quotes within a quoted field must be escaped by "
                       "doubling them.",
                       line_no, i);
    }
  }

  return {};
}
} // namespace Xsv
