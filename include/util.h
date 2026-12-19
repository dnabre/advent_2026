

#ifndef ADVENT_2026_UTIL_H
#define ADVENT_2026_UTIL_H
#include <cstdint>
#include <optional>
#include <string_view>
#include "days.h"
#include <vector>
using namespace std;


// int64_t parse_int64(string_view s) ;
optional<int64_t> parse_int64(string_view );
int32_t parse_int32(string_view ) ;



vector<string> array2DFromFile(const string&);
vector<vector<string>> multi_array2DFromFile(const string &filename);


template <typename Grid>
void print_grid(const Grid& grid) {
    size_t height = grid.size();
    size_t width = grid[0].size();
    println("height: {} width: {} ", height,width);

    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {

            print("{} ", grid[y][x]);
        }
        println("");
    }
}

vector<string_view> split(string_view input, char delimiter);
// vector<string> split(const string_view input, char delimiter);
// vector<string> split(string_view input, char delimiter);
int32_t int32_t_sqrt(int32_t);
int32_t int32_t_sqrt_size_t(const size_t n);
size_t size_t_sqrt(size_t);
void print_execution_time(chrono::steady_clock::time_point ,chrono::steady_clock::time_point end, bool milliseconds = false);

#endif //ADVENT_2026_UTIL_H
