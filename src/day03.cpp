#include "day03.h"
#include "util.h"

#include <fstream>
#include <chrono>
#include <ostream>
#include <unordered_set>

#include "input_files.h"


constexpr string_view DAY_03_PART_1_ANSWER = "355";
constexpr string_view DAY_03_PART_2_ANSWER = "1573";


// #define TEST

constexpr string_view STATES = string_view{"roygbv"};

struct  Point {
    friend std::ostream & operator<<(std::ostream &os, const Point &obj) {
        return os
               << "(" << obj.x << ", " << obj.y << ")";
    }

    friend bool operator<(const Point &lhs, const Point &rhs) {
        if (lhs.x < rhs.x)
            return true;
        if (rhs.x < lhs.x)
            return false;
        return lhs.y < rhs.y;
    }

    friend bool operator<=(const Point &lhs, const Point &rhs) {
        return !(rhs < lhs);
    }

    friend bool operator>(const Point &lhs, const Point &rhs) {
        return rhs < lhs;
    }

    friend bool operator>=(const Point &lhs, const Point &rhs) {
        return !(lhs < rhs);
    }

    int64_t x;
    int64_t y;

    Point(int64_t x_, int64_t y_) {
        x = x_;
        y = y_;
    }
    int64_t L1(Point p) {
        return abs(this->x - p.x) + abs(this->y - p.y);
    }

    int64_t L2(Point p) {
        int64_t dx = this->x - p.x;
        int64_t dy = this->y - p.y;
        return  sqrt((dx * dx) + (dy * dy));
    }


    bool operator==(const Point & point) const = default;
};

template<>
struct std::formatter<Point> : std::formatter<std::string> {
    auto format(const Point& p, std::format_context& ctx) const {
        return std::formatter<std::string>::format(
            std::format("({}, {})", p.x, p.y), ctx);
    }
};




string day03_part_1(const string &filename) {
    vector<string> grid = array2DFromFile(filename);

    size_t height = grid.size();
    size_t width = grid[0].size();
    size_t squares = 0;
    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            for (size_t s = 1; (s + x < width) && (s + y < height); s++) {
                // offset == 0
                if ((grid[y][x] == '#') &&
                    (grid[y][x + s] == '#') &&
                    (grid[y + s][x] == '#') &&
                    (grid[y + s][x + s] == '#')
                ) {
                    // println("square with upper left @ ({}x{})", y,x);
                    squares++;
                }
            }
        }
    }


    return
            to_string(squares);
}


string day03_part_2(const string &filename) {
    vector<string> grid = array2DFromFile(filename);

    size_t height = grid.size();
    size_t width = grid[0].size();
    size_t squares = 0;
    vector<Point> trees;
    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            if (grid[y][x] == '#') {
                trees.push_back(Point(x,y));
            }
        }
    }

    for (Point a : trees) {
        for (Point b: trees) {
            if (a == b) {continue;}
            int64_t dx = b.x - a.x;
            int64_t dy = b.y - a.y;
            if ((dx <= 0) || (dy < 0)) {
                continue;
            }

            int64_t nx = a.x - dy;
            int64_t ny = a.y + dx;
            int64_t mx = b.x - dy;
            int64_t my = b.y + dx;
            if ((0 <= nx) && (nx < width) && (0 <= ny) && (ny < height)  &&
                (0 <= mx) && (mx < width) && (0 <= my) && (my < height)) {
                if (grid[ny][nx] == '#' && grid[my][mx]== '#') {
                    squares++;
                }
            }
        }
    }
    return to_string(squares);
}



bool day03_part1_test() {
    bool all_passed = true;
    {
        for (const auto &[filename, expected_result]: day_03_tests_p1) {
            string a = day03_part_1(filename);
            bool passed = (a == to_string(expected_result));
            println("{} -> {}   correct: {}", filename, a, passed);
            all_passed = all_passed && passed;
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}



void day03() {
    cout << "Advent of Code, Day 03" << '\n';
    cout << "    ---------------------------------------------" << '\n';


#ifdef TEST


    {
        for (const auto& [filename, expected_result]:day_03_tests_p1)
        string filename = "inputs/2026/day_03_test_p1_11.txt";
        string filename = "inputs/2026/day_03_test_p1_04.txt";
        size_t expected_result = 2;
        for (const auto &[filename, expected_result]: day_03_tests_p1) {
            string a = day03_part_1(filename);
            println("{} -> {}   correct: {}", filename, a, a == to_string(expected_result));
        }
    }
    cout << "    ---------------------------------------------\n";
#else

    cout << "\t part 1: ";
    string filename_p1 = day_03_input_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day03_part_1(filename_p1);

        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_1 << "\t";
        println("Execution time: {} us", elapsed.count());
    }
    if (answer_part_1 != DAY_03_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_03_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif


#ifdef TEST


    {
        for (const auto &[filename, expected_result]: day_03_tests_p2)
        {
        // string filename = "inputs/2026/day_03_test_p2_05.txt";
        // size_t expected_result = 5;
            string a = day03_part_2(filename);
            if (a == to_string(expected_result)) {
                println("{} -> {}   correct: true", filename, a);
            } else {
                print("{} -> {}   correct: false \t expected: {}", filename, a, expected_result);
                print(" {}/{} = {}", a, expected_result, stoll(a)/expected_result);
                println();
            }

        }
    }
    cout << "    ---------------------------------------------\n";
#else
    cout << "\t part 2: ";
    string filename_p2 = day_03_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day03_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_2 << "\t";
        println("Execution time: {} us", elapsed.count());
    }

    if (answer_part_2 != DAY_03_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_03_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout << "    ---------------------------------------------\n";
#endif
}
