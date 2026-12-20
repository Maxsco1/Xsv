#include "xsv_field_validator.hpp"
#include <catch2/catch_test_macros.hpp>
#include <format>
#include <string>
#include <utility>
#include <vector>
#include <iostream>

namespace Xsv::test {
TEST_CASE("Unclosed quoted strings fail", "[validate_field]") {
  std::vector<std::string> inputStrings = {
      "\"", "\"abc",
      "\"Consequatur soluta debitis omnis. Vel quia ut ut fuga maiores "
      "repellat ut repellat. Ad ducimus beatae nam laboriosam illum.",
      "abc\""};

  std::vector<ValidationError> expectedErrors = {
    ValidationError(
      ValidationErrorType::UnclosedQuotedField,
        "Quoted field closed incorrectly.", std::make_pair(0, 0)
    ),
    ValidationError(
      ValidationError(ValidationErrorType::UnclosedQuotedField,
        "Quoted field closed incorrectly.", std::make_pair(0, 3))
    ),
    ValidationError(
      ValidationError(ValidationErrorType::UnclosedQuotedField,
        "Quoted field closed incorrectly.", std::make_pair(0, 124))
    ),
    ValidationError(
      ValidationError(ValidationErrorType::UnclosedQuotedField,
        "Quoted field closed incorrectly.", std::make_pair(0, 0))
    )
  };
      

  unsigned i = 0;
  for (auto &s : inputStrings) {
    auto maybeField = FieldValidator::validateField(s, 0);
    REQUIRE(maybeField.error() == expectedErrors[i]);
    i++;
  }
}

TEST_CASE("Incorrectly escaped quotes fail", "[validate_field]") {
  auto expectedError = ValidationError(
      ValidationErrorType::QuoteEscapeInvalid,
      "Quotes within a quoted field must be escaped by doubling them.");

  std::vector<std::string> inputs = {
      "\"\"\"",
      "\"a\"b\"",
      "\"a\"b\"c\"",
      "\"abc\"\"",
      "\"cde\"f\"\"\"",
      "\"cde\"\"\"\"\"f\"\"\"\"\"\"",
      "\"cde\"\"\"\\n\"\"\"\"",
      "\"bc\"\"\"d\"\"\"\""};

  for (auto &input : inputs) {
    CAPTURE(input);
    auto result = FieldValidator::validateField(input, 0);
    REQUIRE(!result.has_value());
    REQUIRE(result.error() == expectedError);
  }
}

TEST_CASE("Closed quoted strings work", "[validate_field]") {
  char separator = ';';
  std::vector<std::string> inputs = {
      "\"\"",
      "\"abc\"",
      "\"cde\"\"f\"\"\"",
      "\"Hello\r\nWorld!\"",
      std::format("\"I{}love{}XSV!\"", separator, separator),
      "\"cde\"\"\"\"f\"\"\"\"\"",
      "\"\"\"\"",
      "\"5\"\" pipe\"",
      "\"a\"\"-b\"",
      "\"\"\"a\""};

  for (auto &input : inputs) {
    REQUIRE(FieldValidator::validateField(input, 0).has_value());
  }
}

TEST_CASE("Quote escape in non-quoted field fails", "[validate_field]") {
  auto expectedError = ValidationError(
      ValidationErrorType::QuoteEscapeInNonQuotedField,
      "Only quoted fields may have quote-escaped strings in them.",
      std::make_pair(0, 0));
  REQUIRE(FieldValidator::validateField("cde\"\"f\"\"g", 0).error() ==
          expectedError);
}
} // namespace Xsv::test
