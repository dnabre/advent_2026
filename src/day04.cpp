#include "days.h"
#include "util.h"

#include <chrono>
#include <ostream>
#include <ranges>
#include <set>

#include "input_files.h"


constexpr string_view DAY_04_PART_1_ANSWER = "7874";
constexpr string_view DAY_04_PART_2_ANSWER = "1772";


// #define TEST

constexpr string_view STATES = string_view{"roygbv"};




static bool all_groups_resolvable(const vector<string> &groups) {
    for (size_t col = 0; col < groups.front().size(); col++) {
        unordered_set<char> column_chars;

        for (const string &g_string: groups) {
            column_chars.insert(g_string[col]);
        }
        column_chars.erase('?');

        // if there are more than one options for a column, can't resolve it
        if (column_chars.size() > 1) {
            return false;
        }
    }
    // all groups can be reduced to no more than 1 character
    return true;
}

/*
static size_t day4_part_1_line_slow(const string &pattern) {
    // original very slow version
    size_t n = pattern.length();
    for (size_t repeated_length = 1; repeated_length < n; repeated_length++) {
        vector<string> result;
        for (size_t starting_from = 0; starting_from < pattern.size(); starting_from += repeated_length) {
            result.push_back(pattern.substr(starting_from, repeated_length));
            result.back().resize(n, '?');
        }
        vector<string> groups = std::move(result);
        for (string g: groups) {
            if (all_groups_resolvable(groups)) {
                return repeated_length;
            }
        }
    }
    // can't reduce string, just hard code the whole thing
    return pattern.length();
}
*/

static bool test_pattern_length(const string & input, size_t length) {
    for (size_t idx_of_rest=0; idx_of_rest < length; idx_of_rest++) {
        char ch = NULL;
        for (size_t idx=idx_of_rest; idx < input.size(); idx += length) {
            if (input[idx] != '?') {
                if (ch == NULL) {
                ch = input[idx];
                } else if (ch != input[idx]) {
                    return false;
                }
            }
        }

    }
    return true;
}

static size_t day4_part_1_line(const string &pattern) {
    /* fast replacement for day4_part_1_line_slow
     * Same basic algorithm - just keep all the data side of the original string itself
     */

    for (size_t i=1; i < pattern.length(); i++) {
        if (test_pattern_length(pattern,i)) {
            return i;
        }

    }
    return pattern.length();
}



string day04_part_1(const string &filename) {
    ifstream in_file(filename);

    vector<string> inputs = views::istream<string>(in_file) | ranges::to<vector>();;
    size_t sum = 0;
    for (const string& s: inputs) {
        sum +=  day4_part_1_line(s);
    }

    return to_string(sum);
}


string day04_part_2(const string &filename) {
    ifstream in_file(filename);

    vector<string> inputs = views::istream<string>(in_file) | ranges::to<vector>();;
    string linked_input;
    for (const string& s: inputs) {
        linked_input += s;
    }
    size_t answer = day4_part_1_line(linked_input);
    return to_string(answer);
}


bool day04_part1_test() {
    bool all_passed = true;
    {
        for (const auto &[filename, expected_result]: day_04_tests_p1) {
            ifstream in_file(filename);
            string test_line;
            getline(in_file, test_line);
            size_t a = day4_part_1_line(test_line);
            bool passed = (a == expected_result);
            if (passed) {
                println("{}: {} -> {}   correct: true", filename, test_line, a);
            } else {
                print("{}: {} -> {}   correct: false \t expected: {}", filename, test_line, a, expected_result);
                println();
            }
            all_passed = all_passed && passed;
        }
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}


bool day04_part2_test() {
    string filename_p2 = day_04_test_file_02;
    bool all_passed = true;
    {
        constexpr size_t DAY04_PART2_TEST = 16;
        string a = day04_part_2(filename_p2);
            bool passed = (a == to_string(DAY04_PART2_TEST));
            all_passed = all_passed && passed;
            if (passed) {
                println("{} -> {}   correct: true", filename_p2, a);
            } else {
                print("{} -> {}   correct: false \t expected: {}", filename_p2, a, DAY04_PART2_TEST);
                println();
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
    string filename_p1 = day_04_input_file;


    // string filename_p1 = day_04_test_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day04_part_1(filename_p1);

        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_1 << "\t";
        println("Execution time: {} μs", elapsed.count());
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
        println("Execution time: {} μs", elapsed.count());
    }

    if (answer_part_2 != DAY_04_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_04_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout << "    ---------------------------------------------\n";
#endif
}
