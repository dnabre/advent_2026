#include "util.h"
#include <charconv>
#include <ranges>

#include "days.h"
optional<int64_t> parse_int64(string_view str) {
    if (str.starts_with('+'))
        str.remove_prefix(1);
    if (str.empty())
        return nullopt;
    int64_t value{};
    auto [ptr, ec] = from_chars(
        str.data(),
        str.data() + str.size(),
        value
    );
    if (ec != errc{} || ptr != str.data() + str.size())
        return nullopt;
    return value;
}
int32_t parse_int32(string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
    int32_t value{};
    const char* first = s.data();
    const char* last = s.data() + s.size();
    from_chars(first, last, value);
    return value;
}

vector<string> array2DFromFile(const string &filename) {
    vector<string> result;
    ifstream in_file(filename);
    if (!in_file) {
        throw runtime_error("Unable to open file: " + filename);
    }
    string line;
    while (getline(in_file, line)) {
        result.push_back(line);
    }
    return result;
}
vector<vector<string>> multi_array2DFromFile(const string& filename) {
    ifstream in_file(filename);
    if (!in_file) {
        throw runtime_error("Unable to open file: " + filename);
    }

    vector<vector<string>> all_grids;
    vector<string> grid;
    string line;

    while (getline(in_file, line)) {
        if (line.empty()) {
            if (!grid.empty()) {
                all_grids.emplace_back(std::move(grid));
                grid.clear();
            }
        } else {
            grid.emplace_back(std::move(line));
        }
    }

    if (!grid.empty()) {
        all_grids.emplace_back(std::move(grid));
    }

    return all_grids;
}


vector<string_view> split(string_view input, char delimiter) {
    vector<string_view> parts;
    while (true) {
        const auto pos = input.find(delimiter);
        parts.emplace_back(input.substr(0, pos));
        if (pos == string_view::npos)
            break;
        input.remove_prefix(pos + 1);
    }
    return parts;
}
int32_t int32_t_sqrt(const int32_t n) {
    return sqrt(static_cast<double>(n)); // NOLINT(*-narrowing-conversions)
}
int32_t int32_t_sqrt_size_t(const size_t n) {
    return sqrt(static_cast<double>(n)); // NOLINT(*-narrowing-conversions)
}
void print_execution_time(chrono::steady_clock::time_point start,chrono::steady_clock::time_point end,
    bool milliseconds)
{
    if (milliseconds) {
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start);

        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} ms", elapsed.count());
    }
    else {
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);

        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
}




template <std::integral T>
T safe_int_div(T num, T denom)
{
    if (denom == 0)
        throw std::runtime_error("Division by zero");

    if constexpr (std::signed_integral<T>) {
        if (num == std::numeric_limits<T>::min() && denom == -1)
            throw std::overflow_error("Integer division overflow");
    }

    if (num % denom != 0)
        throw std::runtime_error("Integer division would discard a fraction");

    return num / denom;
}