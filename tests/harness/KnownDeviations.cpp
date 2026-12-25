#include "KnownDeviations.h"

#include "Expected.h"
#include "TextLines.h"

#include <algorithm>
#include <cstddef>

namespace ipp::test {
namespace {

constexpr char FIELD_SEPARATOR = '\t';
constexpr std::size_t FIELD_COUNT = 3;
constexpr char COMMENT_START = '#';
constexpr std::string_view TEST_DEVIATION_REFERENCE = "Arbeitsplan 2.5, Nr. ";
constexpr std::string_view LLVM_QUESTION_REFERENCE = "Arbeitsplan 2.1, L";
constexpr std::string_view LANGUAGE_QUESTION_REFERENCE = "Arbeitsplan 2.1, S";

std::vector<std::string> splitFields(std::string_view line) {
  std::vector<std::string> fields;
  std::size_t fieldStart = 0;
  while(true) {
    const std::size_t separator = line.find(FIELD_SEPARATOR, fieldStart);
    fields.emplace_back(line.substr(fieldStart, separator - fieldStart));
    if(separator == std::string_view::npos) {
      return fields;
    }
    fieldStart = separator + 1;
  }
}

bool isPositiveNumber(std::string_view text) {
  const bool allDigits = std::all_of(text.begin(), text.end(), [](char digit) { return digit >= '0' && digit <= '9'; });
  return !text.empty() && text.front() != '0' && allDigits;
}

bool isReferenceWithNumber(std::string_view text, std::string_view referenceStart) {
  return text.starts_with(referenceStart) && isPositiveNumber(text.substr(referenceStart.size()));
}

bool isPlanReference(std::string_view text) {
  return isReferenceWithNumber(text, TEST_DEVIATION_REFERENCE) ||
         isReferenceWithNumber(text, LLVM_QUESTION_REFERENCE) ||
         isReferenceWithNumber(text, LANGUAGE_QUESTION_REFERENCE);
}

Expected<KnownDeviation> parseEntry(std::string_view line) {
  const auto fields = splitFields(line);
  if(fields.size() != FIELD_COUNT) {
    return Expected<KnownDeviation>::failure("expected 3 fields separated by TAB, found " +
                                             std::to_string(fields.size()));
  }
  if(fields[0].empty() || fields[1].empty()) {
    return Expected<KnownDeviation>::failure("the test name and the reason must not be empty");
  }
  if(!isPlanReference(fields.back())) {
    return Expected<KnownDeviation>::failure("the third field must be 'Arbeitsplan 2.5, Nr. <n>', "
                                             "'Arbeitsplan 2.1, L<n>' or 'Arbeitsplan 2.1, S<n>'");
  }
  return Expected<KnownDeviation>::success(KnownDeviation{fields[0], fields[1], fields.back()});
}

bool isIgnoredLine(std::string_view line) {
  return line.empty() || line.front() == COMMENT_START;
}

} // namespace

KnownDeviations parseKnownDeviations(std::string_view fileContent) {
  std::vector<KnownDeviation> entries;
  std::vector<std::string> formatErrors;
  const auto lines = splitLines(fileContent);
  for(std::size_t i = 0; i < lines.size(); ++i) {
    if(isIgnoredLine(lines[i])) {
      continue;
    }
    const auto entry = parseEntry(lines[i]);
    if(entry.hasValue()) {
      entries.push_back(entry.value());
    }
    else {
      formatErrors.push_back("line " + std::to_string(i + 1) + ": " + entry.error() + ": '" + lines[i] + "'");
    }
  }
  return KnownDeviations{entries, formatErrors};
}

const KnownDeviation* findKnownDeviation(const KnownDeviations& knownDeviations, std::string_view testName) {
  const auto found = std::find_if(knownDeviations.entries.begin(), knownDeviations.entries.end(),
                                  [testName](const KnownDeviation& entry) { return entry.testName == testName; });
  return found == knownDeviations.entries.end() ? nullptr : &*found;
}

std::vector<std::string> checkKnownDeviations(const KnownDeviations& knownDeviations,
                                              const std::set<std::string>& registeredTests) {
  std::vector<std::string> problems = knownDeviations.formatErrors;
  std::set<std::string> seenTests;
  for(const auto& entry : knownDeviations.entries) {
    if(!registeredTests.contains(entry.testName)) {
      problems.push_back("entry for test '" + entry.testName + "', but there is no such test");
    }
    if(!seenTests.insert(entry.testName).second) {
      problems.push_back("more than one entry for test '" + entry.testName + "'");
    }
  }
  return problems;
}

} // namespace ipp::test
