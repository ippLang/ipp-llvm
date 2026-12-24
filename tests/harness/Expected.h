#pragma once

#include <optional>
#include <string>
#include <utility>

namespace ipp::test {

/// Ergebnis einer Prüfung des Testgerüsts: entweder ein Wert oder eine englische Fehlermeldung.
///
/// **Recherche:** `std::expected` aus C++23 (cppreference, *std::expected*) als Vorbild; das Projekt nutzt C++20
/// (Entwurf 3), deshalb diese kleine Nachbildung. Fehler werden zurückgegeben, nicht geworfen (Entwurf 9).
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
