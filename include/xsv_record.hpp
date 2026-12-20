#pragma once

#include <cstddef>
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

namespace Xsv {
class XsvRecord {
public:
  explicit XsvRecord(std::vector<std::string> fields)
      : m_fields(std::move(fields)) {}
  XsvRecord(std::initializer_list<std::string> fields) : m_fields(fields) {}

  std::size_t size() const { return m_fields.size(); }
  const std::string &operator[](std::size_t which) const {
    return m_fields[which];
  }

  auto begin() const { return m_fields.begin(); }
  auto end() const { return m_fields.end(); }

  // A blank line is read as a single empty field.
  bool isBlank() const { return size() == 1 && m_fields.front().empty(); }

  friend bool operator==(const XsvRecord &, const XsvRecord &) = default;

private:
  std::vector<std::string> m_fields;
};
} // namespace Xsv
