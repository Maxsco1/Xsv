#pragma once

#include <cstddef>
#include <format>
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>

namespace Xsv {
template <typename ErrorType> class XsvError {
public:
  XsvError(ErrorType errorType, std::string message)
      : m_error_type(errorType), m_message(std::move(message)) {}

  XsvError(ErrorType errorType, std::string message,
           std::pair<std::size_t, std::size_t> line_col)
      : m_error_type(errorType), m_message(std::move(message)),
        m_line_col(line_col) {}

  ErrorType getType() const { return m_error_type; }
  std::string_view getMessage() const { return m_message; }

  friend std::ostream &operator<<(std::ostream &os, XsvError &error) {
    bool has_line_col = error.m_line_col.has_value();
    auto line_col = error.m_line_col;

    return os << "Error: {" << "type: " << to_string(error.m_error_type)
              << ", message: " << error.m_message
              << (has_line_col ? std::format("line: {}, column: {}",
                                             line_col->first, line_col->second)
                               : "")
              << "}\n";
  }

  friend bool operator==(const XsvError &error1, const XsvError &error2) {
    return error1.getType() == error2.getType() &&
           error1.getMessage() == error2.getMessage();
  }

private:
  ErrorType m_error_type;
  std::string m_message;
  std::optional<std::pair<std::size_t, std::size_t>> m_line_col;
};
} // namespace Xsv
