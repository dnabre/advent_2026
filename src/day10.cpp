#include <chrono>
#include <map>
#include <ostream>
#include <ranges>

#include <stack>

#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_10_PART_1_ANSWER = "17147,16737";
constexpr string_view DAY_10_PART_2_ANSWER = "33,41";

#define TEST

namespace {

    enum class acc_dir {
        PLUS,
        MINUS
    };

    enum class if_type {
        LESS_THAN,
        GREATER_THAN,
        ALWAYS
    };



    struct Instruct {
        acc_dir dir;
        if_type type;
        int64_t amount;
        int64_t if_amount;
    };
}

template<>
struct std::formatter<Instruct> : std::formatter<std::string> {
    static auto format(const Instruct &p, std::format_context &ctx) {


        if (p.type == if_type::ALWAYS) {
            return std::format_to(ctx.out(),"acc = acc {} {}", (p.dir == acc_dir::PLUS ? "+" : "-"),
                p.amount);
        } else {
            return std::format_to(ctx.out(),"acc = acc {} {} if acc {} {}", (p.dir == acc_dir::PLUS ? "+" : "-"),
               p.amount, (p.type == if_type::LESS_THAN?"<":">"), p.if_amount);
        }

    }
};



string day10_part_1(const string &filename) {
    println("{}", filename);
    ifstream in_file(filename);
    string input;
    vector<Instruct> code;
    while (getline(in_file, input)) {
        Instruct ins;
        println("{}", input);
        auto parts = split(input, ' ');
        println("{}", parts.size());
        if (parts[3] == "+") {
            ins.dir = acc_dir::PLUS;
        } else {
            ins.dir = acc_dir::MINUS;
        }
        ins.amount = parse_int64(parts[4]).value();
        ins.type  = if_type::ALWAYS;
        // if (parts.size() == 9) {
        //     if (parts[8] == "<") {
        //         ins.type = if_type::LESS_THAN;
        //     } else {
        //         ins.type = if_type::GREATER_THAN;
        //     }
        //     ins.if_amount = parse_int64(parts[8]).value();
        // }
        println("{}", ins);

    }


    string answer = "empty";
    return answer;
}



string day10_part_2(const string &filename) {
    ifstream in_file(filename);
    string input;
    string answer = "empty";
    return answer;
}

bool day10_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_10_tests_p1) {
            string a = day10_part_1(filename);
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

bool day10_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_10_tests_p2) {
            string a = day10_part_1(filename);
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


void day10() {
    cout << "Advent of Code, Day 10" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    day10_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_10_input_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day10_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        print_execution_time(start,end);
    }
    if (answer_part_1 != DAY_10_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_10_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif
#ifdef TEST
    day10_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_10_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day10_part_2(filename_p2);
            auto end = chrono::steady_clock::now();
            cout.width(ANSWER_FIELD_WIDTH);
            cout << std::right << answer_part_2;
            print_execution_time(start,end);
    }
    if (answer_part_2 != DAY_10_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_10_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
