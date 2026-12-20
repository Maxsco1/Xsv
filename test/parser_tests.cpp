#include "xsv_parser.hpp"
#include "xsv_parser_error_type.hpp"
#include "xsv_record.hpp"
#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <string_view>
#include <vector>
const std::string TEST_SAMPLE_DIR = "data/";

namespace Xsv::test {
using namespace Xsv;
using Rows = std::vector<XsvRecord>;

class TempXsvFile {
public:
  explicit TempXsvFile(std::string_view content)
      : m_path(std::filesystem::temp_directory_path() /
               ("xsv_parser_test_" + std::to_string(std::random_device{}()) +
                ".xsv")) {
    std::ofstream(m_path, std::ios::binary) << content;
  }
  ~TempXsvFile() { std::filesystem::remove(m_path); }
  TempXsvFile(const TempXsvFile &) = delete;
  TempXsvFile &operator=(const TempXsvFile &) = delete;

  std::string path() const { return m_path.string(); }

private:
  std::filesystem::path m_path;
};

void requireRows(std::string_view content, const Rows &expectedRows) {
  CAPTURE(content);
  TempXsvFile file(content);
  auto parsingResult = XsvParser(file.path(), '-').parse();
  REQUIRE(parsingResult.has_value());
  REQUIRE(parsingResult.value() == XsvFile(file.path(), expectedRows));
}

TEST_CASE("Empty or pure whitespace paths fail on parsing", "[Parser]") {
  std::vector<XsvParser> parsers = {
      XsvParser(std::filesystem::path(""), '-'),
      XsvParser(std::filesystem::path(" "), '-'),
      XsvParser(std::filesystem::path("                "), '-'),
      XsvParser(std::filesystem::path("\t"), '-'),
      XsvParser(std::filesystem::path("\r"), '-'),
      XsvParser(std::filesystem::path("\r\n"), '-'),
      XsvParser(std::filesystem::path("\n\n\n\t\t\r\n\n\n"), '-'),
      XsvParser(std::filesystem::path("\n"), '-')};

  for (auto &parser : parsers) {
    auto const error = std::get<ParserError>(parser.parse().error());
    REQUIRE(error == ParserError(ParserErrorType::InitializationError,
                                 "Empty path passed to the parser."));
  }
}

TEST_CASE("Empty xsv file returns an XsvFile with no rows", "[Parser]") {
  auto parser = XsvParser(TEST_SAMPLE_DIR + "empty.xsv", '-');
  auto parsingResult = parser.parse();
  REQUIRE(parsingResult.has_value());
  REQUIRE(parsingResult.value() == XsvFile(TEST_SAMPLE_DIR + "empty.xsv", {}));
}

TEST_CASE("Attempting to parse nonexistent files throws", "[Parser]") {
  auto expectedError = ParserError(ParserErrorType::InitializationError,
                                   "Path to nonexistent file passed to the "
                                   "parser: \"data/nonexistent.xsv\"");
  auto parsingResult =
      XsvParser(TEST_SAMPLE_DIR + "nonexistent.xsv", '-').parse();

  REQUIRE(!parsingResult.has_value());
  REQUIRE(std::get<ParserError>(parsingResult.error()) == expectedError);
}

TEST_CASE("Attempting to parse rows with different column counts in the same "
          "document fails",
          "[Parser]") {
  auto expectedError = ParserError(ParserErrorType::ColumnMismatchError,
                                   "Expected 3 column(s), found 2.");
  auto parsingResult =
      XsvParser(TEST_SAMPLE_DIR + "3_2_column_mismatch.xsv", '-').parse();

  REQUIRE(!parsingResult.has_value());
  REQUIRE(std::get<ParserError>(parsingResult.error()) == expectedError);
}

TEST_CASE("Parsing inputs I spent a lot of time trying to defend against work.",
          "[Parser]") {
  auto parsingResult =
      XsvParser(TEST_SAMPLE_DIR + "should_work.xsv", '-').parse();
  auto expectedXsvFile =
      XsvFile(TEST_SAMPLE_DIR + "should_work.xsv", {{"\"\""},
                                                    {"\"cde\"\"f\"\"\""},
                                                    {"\"cde\"\"\\r\\n\"\"\""},
                                                    {"\"cde\"\"\\n\"\"\""},
                                                    {"\"cde\"\"\"\"\\n\"\"\"\"\""},
                                                    {"\"\"\"\"\"\""},
                                                    {"abcde"}});

  REQUIRE(parsingResult.has_value());
  auto result_value = parsingResult.value();
  REQUIRE(result_value == expectedXsvFile);
}

TEST_CASE("Splitting works as expected", "[Parser]") {
  auto parsingResult =
      XsvParser(TEST_SAMPLE_DIR + "should_work_2.xsv", '-').parse();
  auto expectedXsvFile = XsvFile(TEST_SAMPLE_DIR + "should_work_2.xsv",
                                 {{"a", "b", "c"},
                                  {"a", "\"bc\"\"\"\"d\"\"\"\"\"", "c"},
                                  {"m", "\"n-\"", "o"},
                                  {"p", "q", "\"-r-\""}});

  REQUIRE(parsingResult.has_value());
  auto result_value = parsingResult.value();
  REQUIRE(result_value == expectedXsvFile);
}

TEST_CASE("Files with the same dimensions but different contents are not equal",
          "[XsvFile]") {
  REQUIRE_FALSE(XsvFile("a.xsv", {{"a", "b"}}) ==
                XsvFile("a.xsv", {{"a", "c"}}));
}

TEST_CASE("Separators after an escaped quote do not split the field",
          "[Parser]") {
  requireRows("\"a\"\"-\"\"b\"-c\n", {{"\"a\"\"-\"\"b\"", "c"}});
}

TEST_CASE("Line breaks within quotes do not end the record", "[Parser]") {
  requireRows("\"a\nb\"-c\nd-e\n", {{"\"a\nb\"", "c"}, {"d", "e"}});
  requireRows("\"a\r\nb\"-c\r\nd-e\r\n", {{"\"a\r\nb\"", "c"}, {"d", "e"}});
  requireRows("\"a\"\"\r\n\"\"\"-c\n", {{"\"a\"\"\r\n\"\"\"", "c"}});
}

TEST_CASE("The final line break is optional", "[Parser]") {
  const Rows expectedRows = {{"a", "b"}, {"c", "d"}};
  requireRows("a-b\nc-d", expectedRows);
  requireRows("a-b\nc-d\n", expectedRows);
  requireRows("a-b\r\nc-d", expectedRows);
  requireRows("a-b\r\nc-d\r\n", expectedRows);
}

TEST_CASE("Empty fields are kept", "[Parser]") {
  requireRows("-b-\n--\n", {{"", "b", ""}, {"", "", ""}});
}

TEST_CASE("Blank lines are ignored", "[Parser]") {
  requireRows("\na-b\n\n\r\n  \nc-d\n\n", {{"a", "b"}, {"c", "d"}});
}

TEST_CASE("The byte 0xFF is not mistaken for the end of the file", "[Parser]") {
  requireRows("a-b\nc\xFF-d\n", {{"a", "b"}, {"c\xFF", "d"}});
}

TEST_CASE("An unclosed quote fails instead of dropping the rest of the file",
          "[Parser]") {
  TempXsvFile file("a-b\nc-\"d\ne-f\n");
  auto parsingResult = XsvParser(file.path(), '-').parse();

  REQUIRE(!parsingResult.has_value());
  REQUIRE(std::get<ValidationError>(parsingResult.error()).getType() ==
          ValidationErrorType::UnclosedQuotedField);
}
} // namespace Xsv::test
