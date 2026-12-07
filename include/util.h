

#ifndef ADVENT_2026_UTIL_H
#define ADVENT_2026_UTIL_H
#include <cstdint>
#include <optional>
#include <string_view>
#include "days.h"
#include <vector>
using namespace std;


int64_t parse_int64(string_view s) ;
int32_t parse_int32(string_view s) ;



vector<string> array2DFromFile(const string&);

template <typename Grid>
void print_grid(const Grid& grid) {
    size_t height = grid.size();
    size_t width = grid[0].size();
    println("height: {} width: {} ", height,width);

    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {

            print("{:4} ", grid[y][x]);
        }
        println("");
    }
}


vector<string> split(const string &input, char delimiter);
int32_t int32_t_sqrt(int32_t);
int32_t int32_t_sqrt_size_t(const size_t n);
size_t size_t_sqrt(size_t);
#endif //ADVENT_2026_UTIL_H
