#include "xsv_field.hpp"
#include "trim.hpp"
#include <utility>
#include <vector>

namespace Xsv {
std::string_view XsvField::getRawValue() const { return m_raw_value; }

std::string_view XsvField::getCleanValue() {
  if (!m_clean_value.has_value()) {
    computeCleanValue();
  }

  return m_clean_value.value();
}

XsvFieldType XsvField::getFieldType() const { return m_field_type; }

std::ostream &operator<<(std::ostream &oStream, const XsvField &xsv_field) {
  return oStream << "XsvField: {Type: " << xsv_field.m_field_type
                 << ", raw value: " << xsv_field.m_raw_value << "}\n";
}

void XsvField::computeCleanValue() {
  if (m_field_type != XsvFieldType::QuotedField) {
    return;
  }

  auto raw_copy = m_raw_value;
  trim(raw_copy);
  raw_copy.erase(0, 1);
  raw_copy.erase(raw_copy.size() - 2, raw_copy.size() - 1);

  std::vector<std::size_t> indexes_to_delete;

  for (unsigned i = 0; i < raw_copy.size(); i++) {
    if (raw_copy[i] == '\"') {
      indexes_to_delete.push_back(i);
      i += 2;
      continue;
    }
  }

  for (auto &index : indexes_to_delete) {
    raw_copy.erase(index, index + 1);
  }

  std::swap(m_raw_value, raw_copy);
}
} // namespace Xsv
