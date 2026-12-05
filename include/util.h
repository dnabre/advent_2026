

#ifndef ADVENT_2026_UTIL_H
#define ADVENT_2026_UTIL_H
#include <cstdint>
#include <optional>
#include <string_view>
#include "days.h"
#include <vector>
using namespace std;
optional<int64_t> parse_int64(std::string_view s);

vector<string> array2DFromFile(string);
void print_grid(vector<string> grid);
#endif //ADVENT_2026_UTIL_H
