#include "util.h"

#include <charconv>
#include <sstream>

#include "days.h"

//
// optional<int64_t> parse_int64(string_view s) {
//     while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
//     while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
//     if (s.empty()) return std::nullopt;
//
//     std::int64_t value{};
//     const char* first = s.data();
//     const char* last  = s.data() + s.size();
//
//     auto [ptr, ec] = from_chars(first, last, value);
//     if (ec != std::errc{} || ptr != last) return std::nullopt;  // bad input, overflow, or trailing junk
//     return value;
// }


int64_t  parse_int64(string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);

    std::int64_t value{};
    const char* first = s.data();
    const char* last  = s.data() + s.size();

    auto [ptr, ec] = from_chars(first, last, value);
    return value;
}


int32_t  parse_int32(string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);

    std::int32_t value{};
    const char* first = s.data();
    const char* last  = s.data() + s.size();

    auto [ptr, ec] = from_chars(first, last, value);
    return value;
}
vector<string> array2DFromFile(const string &filename) {
    vector<string> result;

    ifstream in_file(filename);
    if (!in_file) {
        throw std::runtime_error("Unable to open file: " + filename);
    }

    string line;
    while (getline(in_file, line)) {
        result.push_back(line);
    }
    return result;
}



vector<string> split(const string &input, char delimiter){
    vector<string> parts;
    stringstream ss(input);
    string part;

    while (getline(ss, part, delimiter)) {
        parts.push_back(part);
    }

    return parts;
}

size_t size_t_sqrt(const size_t n) {
    return sqrt(static_cast<double>(n));  // NOLINT(*-narrowing-conversions)
}

int32_t int32_t_sqrt(const int32_t n) {
    return sqrt(static_cast<double>(n));
}

int32_t int32_t_sqrt_size_t(const size_t n) {
    return sqrt(static_cast<double>(n));  // NOLINT(*-narrowing-conversions)
}