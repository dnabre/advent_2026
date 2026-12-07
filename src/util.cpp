#include "util.h"

#include <charconv>
#include <sstream>

#include "days.h"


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

int64_t isqrt(const int64_t n) {
    return isqrt(static_cast<double>(n));  // NOLINT(*-narrowing-conversions)

}