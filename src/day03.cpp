#include "day03.h"
#include "util.h"

#include <fstream>
#include <chrono>

#include "input_files.h"


constexpr string_view DAY_03_PART_1_ANSWER = "355";
constexpr string_view DAY_03_PART_2_ANSWER = "6493";


#define TEST

constexpr string_view STATES = string_view{"roygbv"};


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
    // println("\t grid h: {} w: {}", height, width);

    // print("\t");
    // for (size_t y = 0; y < height; y++) {
    //     for (size_t x = 0; x < width; x++) {
    //         if (grid[y][x] == '#') {
    //             print("({}x{}), ", y, x);
    //         }
    //
    //
    //     }
    // }
    // println();

    return
            to_string(squares);
}





void day03() {
    cout << "Advent of Code, Day 03" << '\n';
    cout << "    ---------------------------------------------" << '\n';


#ifdef TEST


    {
        // for (const auto& [filename, expected_result]:day_03_tests_p1)
        // string filename = "inputs/2026/day_03_test_p1_11.txt";
        // string filename = "inputs/2026/day_03_test_p1_04.txt";
        // size_t expected_result = 2;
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
        for (const auto &[filename, expected_result]: day_03_tests_p2) {

            string a = day03_part_2(filename);
            println("{} -> {}   correct: {}", filename, a, a == to_string(expected_result));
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
