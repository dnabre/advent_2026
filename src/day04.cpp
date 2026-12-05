#include "days.h"
#include "util.h"

#include <chrono>
#include <ostream>
#include <ranges>
#include <unordered_set>

#include "input_files.h"


constexpr string_view DAY_04_PART_1_ANSWER = "355";
constexpr string_view DAY_04_PART_2_ANSWER = "1573";


// #define TEST

constexpr string_view STATES = string_view{"roygbv"};


string day04_part_1(const string &filename) {
    ifstream in_file(filename);

    vector<string> inputs = std::views::istream<string>(in_file) | std::ranges::to<std::vector>();;
    for (string s: inputs) {
        println("{}", s);
    }

    size_t answer = 1;
    return to_string(answer);
}


string day04_part_2(const string &filename) {

    size_t answer = 1;
    return to_string(answer);
}


bool day04_part1_test() {
    bool all_passed = true;
    {
        for (const auto &[filename, expected_result]: day_04_tests_p1) {
            string a = day04_part_1(filename);
            bool passed =   (a == to_string(expected_result));
            if (passed) {
                println("{} -> {}   correct: true", filename, a);
            } else {
                print("{} -> {}   correct: false \t expected: {}", filename, a, expected_result);
                println();
            }
            all_passed = all_passed && passed;
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}


bool day04_part2_test() {
    bool all_passed = true;
    {
        for (const auto &[filename, expected_result]: day_04_tests_p2) {
            string a = day04_part_2(filename);
            bool passed =(a == to_string(expected_result));
            all_passed = all_passed && passed;
            if (passed) {
                println("{} -> {}   correct: true", filename, a);
            } else {
                print("{} -> {}   correct: false \t expected: {}", filename, a, expected_result);
                println();
            }
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}

void day04() {
    cout << "Advent of Code, Day 04" << '\n';
    cout << "    ---------------------------------------------" << '\n';


#ifdef TEST

    day04_part1_test();

#else

    cout << "\t part 1: ";
    // string filename_p1 = day_04_input_file;
    string filename_p1 = day_04_test_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day04_part_1(filename_p1);

        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_1 << "\t";
        println("Execution time: {} us", elapsed.count());
    }
    if (answer_part_1 != DAY_04_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_04_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif


#ifdef TEST
    day04_part2_test();

#else
    cout << "\t part 2: ";
    string filename_p2 = day_04_input_file;

    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day04_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_2 << "\t";
        println("Execution time: {} us", elapsed.count());
    }

    if (answer_part_2 != DAY_04_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_04_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout << "    ---------------------------------------------\n";
#endif
}
