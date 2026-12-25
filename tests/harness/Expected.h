#pragma once

#include <optional>
#include <string>
#include <utility>

namespace ipp::test {

/// Result of a check of the test harness: either a value or an English error message.
///
/// **Sources:** modelled on `std::expected` from C++23 (cppreference, *std::expected*); the project uses C++20
/// (docs/entwurf.md, section 3), hence this small imitation. Errors are returned, not thrown (docs/entwurf.md,
/// section 9).
template <typename T> class Expected final {
public:
  static Expected success(T value) {
    return Expected(std::optional<T>(std::move(value)), std::string());
  }

  static Expected failure(std::string message) {
    return Expected(std::nullopt, std::move(message));
  }

  [[nodiscard]] bool hasValue() const {
    return content.has_value();
  }

  [[nodiscard]] const T& value() const {
    return *content;
  }

  [[nodiscard]] const std::string& error() const {
    return message;
  }

private:
  Expected(std::optional<T> content, std::string message) : content(std::move(content)), message(std::move(message)) {}

  const std::optional<T> content;
  const std::string message;
};

} // namespace ipp::test
