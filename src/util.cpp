#include "util.h"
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

void print_grid(vector<string> grid) {
    size_t height = grid.size();
    size_t width = grid[0].size();
    println("height: {} width: {} ", height,width);

    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {

            print("{}", grid[y][x]);
        }
        println("");
    }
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