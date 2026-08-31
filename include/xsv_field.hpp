#pragma once
#include <optional>
#include <ostream>
#include <string>
#include <string_view>

namespace Xsv {
enum XsvFieldType { QuotedField, UnquotedField };

class XsvField {
public:
  XsvField(XsvFieldType xsv_field_type, std::string raw_value)
      : m_field_type(xsv_field_type), m_raw_value(std::move(raw_value)),
        m_clean_value(xsv_field_type == XsvFieldType::UnquotedField
                          ? std::make_optional(raw_value)
                          : std::nullopt) {}

  std::string_view getRawValue() const;
  std::string_view getCleanValue();
  XsvFieldType getFieldType() const;
  friend std::ostream &operator<<(std::ostream &, const XsvField &);

private:
  XsvFieldType m_field_type;
  std::string m_raw_value;
  std::optional<std::string> m_clean_value;

  void computeCleanValue();
};
} // namespace Xsv
