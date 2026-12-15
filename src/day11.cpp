#include <chrono>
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
#include <unordered_set>
#include <algorithm>
constexpr string_view DAY_11_PART_1_ANSWER = "13059428";
constexpr string_view DAY_11_PART_2_ANSWER = "142216182003510";
constexpr int64_t ACC_START_VALUE = 2026L;
const vector<int64_t> PART2_TEST_RANGE = {
    412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447,
    448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477,
    478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507
};
constexpr int64_t range_min = std::numeric_limits<int64_t>::min();
constexpr int64_t range_max = std::numeric_limits<int64_t>::max();

// #define TEST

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
            case if_type::GREATER_THAN:
                return "if_type::GREATER_THAN";
            case if_type::ALWAYS:
                return "if_type::ALWAYS";
            default:
                return "garage";
        }
    }
    struct Instruct {
        acc_dir dir{};
        if_type type = if_type::ALWAYS;
        int64_t amount{};
        int64_t if_amount{};
    };
    struct Range {
        int64_t left;
        int64_t right;
        auto operator<=>(this Range const &, Range const &) = default; // so we can sort them
    };
}
template<>
struct std::formatter<Instruct> {
    constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }
    auto format(const Instruct &p, std::format_context &ctx) const {
        auto out = ctx.out();
        out = (p.dir == acc_dir::PLUS)
            ? std::format_to(out, "acc = acc + {}", p.amount)
            : std::format_to(out, "acc = {} - acc", p.amount);
        if (p.type != if_type::ALWAYS) {
            out = std::format_to(out, " if acc {} {}",
                              p.type == if_type::LESS_THAN ? '<' : '>', p.if_amount);
        }

        return out;
    }
};

static int64_t run_ins(const Instruct &ins, int64_t start_acc) {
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
static int64_t run_code(const vector<Instruct> &code) {
    int64_t acc = ACC_START_VALUE;
    for (const Instruct &ins: code) {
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
string day11_part_1(const string &filename) {
    ifstream in_file(filename);
    vector<Instruct> code;
    string input;
    while (getline(in_file, input)) {
        code.push_back(parse_instruction(input));
    }
    int64_t acc = run_code(code);
    string answer = to_string(acc);
    return answer;
}
static int64_t undo_math(int64_t out, int64_t amount, acc_dir dir) {
    int64_t in;
    if (dir == acc_dir::PLUS) {
        in = out - amount;
    } else {
        in = amount - out;
    }
    return in;
}
static Range undo_instruction(const Instruct &ins, Range r) {
    return ins.dir == acc_dir::PLUS
               ? Range{r.left - ins.amount, r.right - ins.amount}
               : Range{ins.amount - r.right, ins.amount - r.left};
}
static vector<Range> merge_ranges(vector<Range> in_ranges) {
    ranges::sort(in_ranges);
    vector<Range> result;
    for (const Range &r: in_ranges) {
        if (!result.empty() && (r.left - result.back().right) <= 1) {
            result.back().right = max(result.back().right, r.right);
        } else {
            result.push_back(r);
        }
    }
    return result;
}
static vector<Range> find_inputs_for( vector<Instruct> &code,  vector<Range> &start_ranges) {
    vector<Range> ranges = start_ranges;
    for ( Instruct &ins: code | views::reverse) {
        vector<Range> next;
        for ( Range &p: ranges) {
             Range n = undo_instruction(ins, p);
            switch (ins.type) {
                case if_type::ALWAYS:
                    next.push_back(n);
                    break;
                case if_type::LESS_THAN:
                    if (n.left < ins.if_amount)
                    {   next.push_back({n.left, min(ins.if_amount - 1, n.right)});}

                    if (p.right >= ins.if_amount)
                    {   next.push_back({max(p.left, ins.if_amount), p.right});}

                    break;
                case if_type::GREATER_THAN:
                    if (n.right > ins.if_amount)
                    {  next.push_back({max(ins.if_amount + 1, n.left), n.right});}

                    if (p.left <= ins.if_amount)
                    {  next.push_back({p.left, min(ins.if_amount, p.right)});}

                    break;
            }
        }
        ranges = merge_ranges(std::move(next));
    }
    return ranges;
}

string day11_part_2(const string &filename) {
    ifstream in_file(filename);
    vector<Instruct> code;
    string input;
    while (getline(in_file, input)) {
        code.push_back(parse_instruction(input));
    }
    vector<Range> rr{{ACC_START_VALUE, ACC_START_VALUE}};
    rr = find_inputs_for(code, rr);
    int64_t total = 0;
    for (Range const &r: rr) {
        total += 1 + r.right - r.left;
    }
    return to_string(total);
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
    string answer_part_1;
    {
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
    string answer_part_2;
    {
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
