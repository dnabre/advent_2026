#include <chrono>
#include <map>
#include <ostream>
#include <ranges>

#include <stack>

#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_12_PART_1_ANSWER = "17147,16737";
constexpr string_view DAY_12_PART_2_ANSWER = "33,41";


// #define TEST

string day12_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;

    string answer = "empty";
    return answer;
}



string day12_part_2(const string &filename) {
    ifstream in_file(filename);
    string input;
    string answer = "empty";
    return answer;
}

bool day12_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_07_tests_p1) {
            string a = day12_part_1(filename);
            bool passed = (a == expected_result);
            if (passed) {
                println("{}: -> {}   correct: true", filename, a);
            } else {
                print("{}: ->  {}    correct: false \t expected: {}", filename, a, expected_result);
                println();
            }
            all_passed = all_passed && passed;
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}

bool day12_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_12_tests_p2) {
            string a = day12_part_1(filename);
            bool passed = (a == expected_result);
            if (passed) {
                println("{}: -> {}   correct: true", filename, a);
            } else {
                print("{}: ->  {}    correct: false \t expected: {}", filename, a, expected_result);
                println();
            }
            all_passed = all_passed && passed;
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}


void day12() {
    cout << "Advent of Code, Day 12" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    day12_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_12_input_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day12_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_12_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_12_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif
#ifdef TEST
    day12_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_12_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day12_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start); // cout << "\t ";
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_2 != DAY_12_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_12_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
