#include <catch2/catch_test_macros.hpp>
#include "xsv_parser.hpp"
#include "xsv_parser_error_type.hpp"
const std::string TEST_SAMPLE_DIR = "data/";

namespace Xsv::test {
using namespace Xsv;
TEST_CASE("Empty or pure whitespace paths fail on parsing", "[Parser]") {
    std::vector<XsvParser> parsers = {
        XsvParser(std::filesystem::path(""), '-'),
        XsvParser(std::filesystem::path(" "), '-'),
        XsvParser(std::filesystem::path("                "), '-'),
        XsvParser(std::filesystem::path("\t"), '-'),
        XsvParser(std::filesystem::path("\r"), '-'),
        XsvParser(std::filesystem::path("\r\n"), '-'),
        XsvParser(std::filesystem::path("\n\n\n\t\t\r\n\n\n"), '-'),
        XsvParser(std::filesystem::path("\n"), '-')
    };

    for (auto& parser : parsers) {
        auto const error = std::get<ParserError>(parser.parse().error());
        REQUIRE(error == ParserError(ParserErrorType::InitializationError, "Empty path passed to the parser."));
    }
}

TEST_CASE("Empty xsv file returns an XsvFile with no rows", "[Parser]") {
    auto parser = XsvParser(TEST_SAMPLE_DIR + "empty.xsv", '-');
    auto parsingResult = parser.parse();
    REQUIRE(parsingResult.has_value());
    REQUIRE(parsingResult.value() == XsvFile(TEST_SAMPLE_DIR + "empty.xsv", {}));
}

TEST_CASE("Attempting to parse nonexistent files throws", "[Parser]") {
    auto expectedError = ParserError(ParserErrorType::InitializationError, "Path to nonexistent file passed to the parser: \"data/nonexistent.xsv\"");
    auto parsingResult = XsvParser(TEST_SAMPLE_DIR + "nonexistent.xsv", '-').parse();

    REQUIRE(!parsingResult.has_value());
    REQUIRE(std::get<ParserError>(parsingResult.error()) == expectedError);
}

TEST_CASE("Attempting to parse rows with different column counts in the same document fails", "[Parser]") {
    auto expectedError = ParserError(ParserErrorType::ColumnMismatchError, "Expected 3 column(s), found 2.");
    auto parsingResult = XsvParser(TEST_SAMPLE_DIR + "3_2_column_mismatch.xsv", '-').parse();

    REQUIRE(!parsingResult.has_value());
    REQUIRE(std::get<ParserError>(parsingResult.error()) == expectedError);
}

TEST_CASE("Parsing inputs I spent a lot of time trying to defend against work.", "[Parser]") {
    auto parsingResult = XsvParser(TEST_SAMPLE_DIR + "should_work.xsv", '-').parse();
    auto expectedXsvFile = XsvFile(TEST_SAMPLE_DIR + "should_work.xsv", {
        {"\"\""},
        {"\"cde\"\"f\"\"\""},
        {"\"cde\"\"\r\n\"\"\""},
        {"\"cde\"\"\n\"\"\""},
        {"\"cde\"\"\"\n\"\"\"\""},
        {"\"\"\"\"\"\""},
        {"abcde"}
    });

    REQUIRE(parsingResult.has_value());
    auto result_value = parsingResult.value();
    REQUIRE(result_value == expectedXsvFile);
}

TEST_CASE("Splitting works as expected", "[Parser]") {
    auto parsingResult = XsvParser(TEST_SAMPLE_DIR + "should_work_2.xsv", '-').parse();
    auto expectedXsvFile = XsvFile(TEST_SAMPLE_DIR + "should_work_2.xsv", {
        {"a", "b", "c"},
        {"a", "\"bc\"\"\"d\"\"\"\"", "c"},
        {"m", "\"n-\"", "o"},
        {"p", "q", "\"-r-\""}
    });

    REQUIRE(parsingResult.has_value());
    auto result_value = parsingResult.value();
    REQUIRE(result_value == expectedXsvFile);
}
}