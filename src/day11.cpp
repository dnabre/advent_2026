#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <stack>
#include "days.h"
#include "util.h"
#include "input_files.h"
#include <format>
#include <print>
#include <vector>
#include <cstdint>
constexpr string_view DAY_11_PART_1_ANSWER = "13059428";
constexpr string_view DAY_11_PART_2_ANSWER = "142216182003510";
constexpr int64_t ACC_START_VALUE = 2026L;
const vector<int64_t> PART2_TEST_RANGE = {
    412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447,
    448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477,
    478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507
};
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
    string to_string_if_type(if_type f) {
        switch (f) {
            case if_type::LESS_THAN:
                return "if_type::LESS_THAN";
                break;
            case if_type::GREATER_THAN:
                return "if_type::GREATER_THAN";
                break;
            case if_type::ALWAYS:
                return "if_type::ALWAYS";
                break;
            default:
                return "garage";
        }
    }
    struct Instruct {
        acc_dir dir;
        if_type type = if_type::ALWAYS;
        int64_t amount;
        int64_t if_amount;
    };
    struct Range {
        // inclusive
        int64_t left;
        int64_t right;
        Range add(int64_t value) {
            return {left + value, right + value};
        }
        Range sub(int64_t value) {
            return {left - value, right - value};
        }

        vector<Range> less_than(int64_t value) {
            vector<Range> res;
            if (value > right) {
                res.push_back(*this);
            } else  if (value < left) {
                // do nothing
            } else {
            // value is in middle, split
            Range nr = Range{left,  value -1};
                res.push_back(nr);
            }
            return res;
        }
        vector<Range> greater_than(int64_t value) {
            vector<Range> res;
            if (value < left) {
                res.push_back(*this);
            }
            else if (value > right) {
                // do nothing
            } else {
            Range nr =Range{value + 1, right};
                res.push_back(nr);
        }
            return res;

        }
        size_t size() {
            return 1 + right - left;
        }
    };
}
template<>
struct std::formatter<Instruct> : std::formatter<std::string> {
    static auto format(const Instruct &p, std::format_context &ctx) {
        string sb = "acc = ";
        if (p.dir == acc_dir::PLUS) {
            sb += std::format("acc + {}", p.amount);
        } else {
            sb += std::format("{} - acc", p.amount);
        }
        if (p.type != if_type::ALWAYS) {
            if (p.type == if_type::GREATER_THAN) {
                sb += std::format(" if acc > {}", p.if_amount);
            } else {
                sb += std::format(" if acc > {}", p.if_amount);
            }
        }
        return std::format_to(ctx.out(), "{}", sb);
    }
};
template<>
struct std::formatter<Range> {
    constexpr auto parse(std::format_parse_context &ctx) {
        return ctx.begin();
    }
    template<class FormatContext>
    auto format(const Range &p, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "[{},{}]", p.left, p.right);
    }
};
int64_t run_ins(const Instruct &ins, int64_t start_acc) {
    int64_t acc = start_acc;
    bool run = false;
    switch (ins.type) {
        case if_type::LESS_THAN:
            run = (acc < ins.if_amount);
            break;
        case if_type::GREATER_THAN:
            run = (acc > ins.if_amount);
            break;
        case if_type::ALWAYS:
            run = true;
            break;
    }
    if (run) {
        if (ins.dir == acc_dir::PLUS) {
            acc = acc + ins.amount;
        } else {
            acc = ins.amount - acc;
        }
    }
    return acc;
}
int64_t run_code(const vector<Instruct> &code, int64_t start_acc) {
    int64_t acc = start_acc;
    for (Instruct ins: code) {
        acc = run_ins(ins, acc);
    }
    return acc;
}
static Instruct parse_instruction(const string &input) {
    Instruct ins;
    vector<string_view> parts = split(input, ' ');
    if (parts[3] == "+") {
        ins.dir = acc_dir::PLUS;
        ins.amount = parse_int64(parts[4]).value();
    } else {
        ins.dir = acc_dir::MINUS;
        ins.amount = parse_int64(parts[2]).value();
    }
    if (parts.size() < 6) {
        ins.type = if_type::ALWAYS;
    } else {
        if (parts[7] == "<") {
            ins.type = if_type::LESS_THAN;
        } else {
            ins.type = if_type::GREATER_THAN;
        }
        ins.if_amount = parse_int64(parts[8]).value();
    }
    return ins;
}


vector<Range> range_acc_math(Range r, Instruct ins)  {
    int64_t o_left, o_right;
    if (ins.dir == acc_dir::PLUS) {
        o_left = r.left - ins.amount;
        o_right = r.right - ins.amount;
        // return {left - ins.amount, right - ins.amount};
    } else {
        // acc - range
        // return {ins.amount + left, ins.amount + right};
        o_left = ins.amount + r.left;
        o_right = ins.amount + r.right;
    }
    Range n_r = {o_left, o_right};
    if (ins.type == if_type::ALWAYS) {
        return {n_r};
    } else {
        if (ins.type == if_type::GREATER_THAN) {
            auto qw = n_r.greater_than(ins.if_amount);
               println("qw: {}", qw);
            return  qw;
            // /10 : acc = 4769 - acc if acc > 2385
        } else if (ins.type == if_type::LESS_THAN) {
            auto qw = n_r.less_than(ins.if_amount);
            println("qw: {}", qw);
            return  qw;

        } else {
            println("error, unknown if_type: {}", to_string_if_type(ins.type));
            exit(-1);
        }
    }
}


string day11_part_1(const string &filename) {
    ifstream in_file(filename);
    vector<Instruct> code;
    string input;
    while (getline(in_file, input)) {
        code.push_back(parse_instruction(input));
    }
    int64_t acc = run_code(code, ACC_START_VALUE);
    string answer = to_string(acc);
    return answer;
}
string day11_part_2(const string &filename) {
    ifstream in_file(filename);
    println("\n code is from file: {}", filename);
    vector<Instruct> code;
    string input;
    while (getline(in_file, input)) {
        code.push_back(parse_instruction(input));
    }
    Range initlal(ACC_START_VALUE, ACC_START_VALUE+1000);
    println("initial: {}", initlal);
    println("initial lt 5000: {}", initlal.less_than(5000));
    println("initial lt 2500: {}", initlal.less_than(2000));
    println("initial lt 2000: {}", initlal.less_than(2000));
    println("initial lt 50: {}", initlal.less_than(50));



    return "empty";

    println("initial: {}", initlal);
    vector<Range> rs;
    rs.push_back(initlal);
    println("rs: {}", rs);
    for (int64_t i = code.size() - 1; i >= 0; i--) {
        println("{:4} : {:30} \t {}", i, code[i], rs);
        Instruct ins = code[i];
        vector<Range> step_rs;
        println("ins.type: {}", to_string_if_type(ins.type));
        println("ins: {}", ins);
        for (Range r: rs) {
            vector<Range> new_rs = range_acc_math(r,ins);
            println("new_rs: {}", new_rs);
            for (Range nr: new_rs) {
                println("\t nr: {}", nr);
                int64_t n_left, n_right;
                n_left = run_ins(ins, nr.left);
                n_right = run_ins(ins, nr.right);
                println("\t\t math: ({}, {}) \t \t nn", n_left, n_right);
                step_rs.push_back(nr);
            }
            // println("rs: {}", rs);
            println("step_rs: {}", step_rs);
            rs = step_rs;
        }
    }
    println("\n done");
    int64_t acc = 2;
    string answer = to_string(acc);
    return answer;
}
bool day11_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_11_tests_p1) {
            string a = day11_part_1(filename);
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
bool day11_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_11_tests_p2) {
            string a = day11_part_2(filename);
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
void day11() {
    cout << "Advent of Code, Day 11" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right <<
            "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    day11_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_11_input_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day11_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        print_execution_time(start, end);
    }
    if (answer_part_1 != DAY_11_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_11_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif
#ifdef TEST
    day11_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_11_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day11_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        print_execution_time(start, end);
    }
    if (answer_part_2 != DAY_11_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_11_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right <<
            "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
