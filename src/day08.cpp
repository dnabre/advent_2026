#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_08_PART_1_ANSWER = "jbcdhvdfvbcdfnjb";
constexpr string_view DAY_08_PART_2_ANSWER = "fdhvnjbbvfnjbcdh";
constexpr uint64_t PART_2_DISPLACEMENT = 100000000000000L;

// #define TEST

namespace {
    struct Problem {
        string seed;
        int64_t start{};
        int64_t length{};
    };
}
template<>
struct std::formatter<Problem> : std::formatter<std::string> {
    static auto format(const Problem &p, std::format_context &ctx) {
        return std::format_to(ctx.out(),
                              "Seed: {} \nPassword start: {} \nPassword length:, {}", p.seed, p.start, p.length);
    }
};
static void parse_problem(const string &filename, Problem &prob) {
    ifstream in_file(filename);
    string input;
    getline(in_file, input);
    input.erase(0, 6);
    prob.seed = input;
    getline(in_file, input);
    input.erase(0, 16);
    prob.start = parse_int64(input).value();
    getline(in_file, input);
    input.erase(0, 17);
    prob.length = parse_int64(input).value();
}


/*
 *  call step=n
 *
 *  at each step, we add n letters to string
 *
 *  step n copies n letters
 *  it starting copying from pos = step *2 - 2 = 2n - 2
 *
 *  pos 12 (step 4, slot 1) was copied from position 2*4 - 2 -1 = 5
 *  slot p came from position 2n - 2 - p
 */
char reduce_index(const string& seed, uint64_t idx) {
    // reduce idx until it fits within seed
    while (idx >= seed.length()) {
        // How many character past the  seed are we?
        uint64_t offset = idx -= seed.length();

        // Work back the offset for each step
        uint64_t step =1;
        while (offset >= step) {
            offset -= step;
            step++;
        }
        // same calcuation as before for starting pos on a given step
        uint64_t starting_pos = (2 * step - 2);
        // adjust for the reduced offset
        idx =  starting_pos - offset;

    }
    return seed[idx];
}

string day08_part_1(const string &filename) {
    Problem prob;
    parse_problem(filename, prob);
    string code = prob.seed;
    uint64_t step = 1;
    // println();
    while (code.length() < (prob.start + prob.length)) {
        // println("Step {}:", step);
        // println("{}", code);
        uint64_t num = 0;
        uint64_t pos = step * 2 - 2;
        // vector<uint64_t> read_pos;
        // vector<uint64_t> write_pos;
        while (num < step) {
            // read_pos.push_back(pos);
            char ch = code[pos];
            code.push_back(ch);
            // write_pos.push_back(code.length()-1);
            pos--;
            num++;
        }
        // string debug(code.length(), ' ');
        // for (uint64_t i : read_pos) {
        // debug[i] = '^';
        // }
        // for (uint64_t i: write_pos) {
        // debug[i] = 'v';
        // }
        // println("{}",debug);
        // println("{}", code);
        // println();
        step++;
    }
    string password;
    string debug(code.length(), ' ');
    // vector<uint64_t> pass_pos;
    for (uint64_t i = prob.start - 1; i < prob.length + prob.start - 1; i++) {
        // pass_pos.push_back(i);
        password.push_back(code[i]);
    }
    // for (uint64_t i : pass_pos) {
    // debug[i] = '^';
    // }
    // println("{}",code);
    // println("{}", debug);
    // println("password: {}",password);
    // println("problem: \n{}",prob );
    return password;
}
string day08_part_2(const string &filename) {
    Problem prob;
    parse_problem(filename, prob);
    // println("\n\nproblem:\n{}", prob);
    // prob.start += PART_2_DISPLACEMENT;
    // println("\nproblem:\n{}", prob);
    // println();

    string seed = prob.seed;
    uint64_t start = prob.start;
    uint64_t length = prob.length;
    uint64_t first = start - 1 + PART_2_DISPLACEMENT;
    string password;
    for (uint64_t i = first; i < (first+length); i++) {
        char ch = reduce_index(seed,i);
        password.push_back(ch);
    }
    // println("p.length(): {}", p.length());
    // println("p: {}", p);
    return password;
}

bool day08_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_08_tests_p1) {
            string a = day08_part_1(filename);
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
bool day08_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_08_tests_p2) {
            string a = day08_part_2(filename);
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
void day08() {
    cout << "Advent of Code, Day 08" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    day08_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_08_input_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day08_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_08_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_08_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif
#ifdef TEST
    day08_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_08_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day08_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start); // cout << "\t ";
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_2 != DAY_08_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_08_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
