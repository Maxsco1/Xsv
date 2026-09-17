#include "xsv_field_validator.hpp"
#include "xsv_validation_error_type.hpp"
#include <numeric>
#include <iostream>

bool is_all_quotes(const std::string& field) {
  for (auto& ch : field) {
    if (ch != '"') {
      return false;
    }
  }

  return true;
}

std::expected<std::size_t, Xsv::ValidationError> handle_nested_quote(const std::string& field_substring, std::size_t line_no) {
  std::size_t quotes_left = 0;
  std::size_t quotes_right = 0;
  bool increment_left = true;
  std::string nested_quote_str;
  std::size_t* current_quote_count = &quotes_left;

  if (is_all_quotes(field_substring)) {
    if (field_substring.size() % 2 != 0) {
      return std::unexpected(Xsv::ValidationError(
        Xsv::ValidationErrorType::QuoteEscapeInvalid,
        "I expect an even number of quotes in an all-quotes string",
        std::make_pair(line_no, 0)));
    }

    return field_substring.size();
  }

  for (std::size_t i = 0; i < field_substring.size(); i++) {
    char current = field_substring[i];

    if (!increment_left && current != '"') {
      if (quotes_left != quotes_right) {
        return std::unexpected(Xsv::ValidationError(
          Xsv::ValidationErrorType::QuoteEscapeInvalid,
          std::format("Invalid quote escaping. I expect an equal number of double quotes around {}", nested_quote_str),
          std::make_pair(line_no, i)));
      }

      if (quotes_left == 1) {
        return std::unexpected(Xsv::ValidationError(
          Xsv::ValidationErrorType::QuoteEscapeInvalid,
          "Nested quotes must be escaped.",
          std::make_pair(line_no, i)));
      }

      return i;
    }

    if (field_substring[i] == '"') {
      (*current_quote_count)++;
    } else {
      nested_quote_str.push_back(current);
      current_quote_count = &quotes_right;
      continue;
    }
  }


  if (quotes_left != quotes_right) {
    return std::unexpected(Xsv::ValidationError(
      Xsv::ValidationErrorType::QuoteEscapeInvalid,
      std::format("Invalid quote escaping. I expect an equal number of double quotes around {}", nested_quote_str),
      std::make_pair(line_no, field_substring.size())));
  }

  return field_substring.size();
}

namespace Xsv {
std::expected<void, ValidationError>
FieldValidator::validateField(const std::string &field, std::size_t line_no) {
  if (field.empty()) {
    return {};
  }

  char first_character = field[0];
  char last_character = field[field.size() - 1];
  std::optional<std::size_t> invalid_quoting_error_column;

  if (first_character == '"' && field.size() < 2) {
    invalid_quoting_error_column = 0;
  }

  if (first_character == '"' && last_character != '"') {
    invalid_quoting_error_column = 0;
  }

  if (first_character != '"' && last_character == '"') {
    invalid_quoting_error_column = field.size() - 1;
  }

  if (invalid_quoting_error_column.has_value()) {
    return std::unexpected(
        ValidationError(ValidationErrorType::UnclosedQuotedField,
                             "Quoted field closed incorrectly.",
                             std::make_pair(line_no, invalid_quoting_error_column.value())));
  }

  bool is_quoted = (first_character == last_character) && first_character == '"';
  auto field_without_surrounding_quotes = is_quoted ? field.substr(1, field.size() - 2) : field;

  for (unsigned i = 0; i < field_without_surrounding_quotes.size(); i++) {
    char current = field_without_surrounding_quotes[i];

    if (current == '"') {
      if (!is_quoted) {
        return std::unexpected(ValidationError(
          Xsv::ValidationErrorType::QuoteEscapeInNonQuotedField,
          "Only quoted fields may have quote-escaped strings in them.",
          std::make_pair(line_no, i)));
      } else {
        auto maybe_increment = handle_nested_quote(field_without_surrounding_quotes.substr(i), line_no);

        if (maybe_increment.has_value()) {
          i += maybe_increment.value();
        } else {
          return std::unexpected(maybe_increment.error());
        }
      }
    }
  }

  return {};
}
} // namespace Xsv
