#include "util.h"

#include <charconv>

optional<int64_t> parse_int64(string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
    if (s.empty()) return std::nullopt;

    std::int64_t value{};
    const char* first = s.data();
    const char* last  = s.data() + s.size();

    auto [ptr, ec] = from_chars(first, last, value);
    if (ec != std::errc{} || ptr != last) return std::nullopt;  // bad input, overflow, or trailing junk
    return value;
}
