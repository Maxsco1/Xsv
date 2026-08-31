#pragma once

#include "xsv_validation_error_type.hpp"
#include <cstddef>
#include <expected>
#include <string>

namespace Xsv {
class FieldValidator {
public:
  static std::expected<void, ValidationError>
  validateField(const std::string &field, std::size_t line_no);
};
} // namespace Xsv
