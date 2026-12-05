#include <algorithm>

#include "days.h"
#include "util.h"

#include <chrono>
#include <ostream>
#include <ranges>
#include <set>

#include "input_files.h"


constexpr string_view DAY_05_PART_1_ANSWER = "7874";
constexpr string_view DAY_05_PART_2_ANSWER = "1772";


#define TEST

namespace {
    enum class Cmd {
        Append,
        Multiply,
        Divide,
        Replace,
        Octal,
        BackSpace,
    };
}

using Op = pair<Cmd, int64_t>;

// static string to_string(Cmd cmd) {
//     switch (cmd) {
//         case Cmd::Append: return "Append";
//         case Cmd::Multiply: return "Multiply";
//         case Cmd::Divide: return "Divide";
//         case Cmd::Replace: return "Replace";
//         case Cmd::Octal: return "Octal";
//         case Cmd::BackSpace: return "BackSpace";
//     }
//     return "Invalid";
// }

static string to_string(const Op &op) {
    Cmd c = op.first;
    int64_t arg = op.second;
    switch (c) {
        case Cmd::Octal: return "[oct]";
            case Cmd::BackSpace: return "[bksp]";
        case Cmd::Append: return format("[{}]", arg);
            case Cmd::Multiply: return format("[*{}]", arg);
            case Cmd::Divide: return format("[/{}]", arg);
            case Cmd::Replace: {
                int64_t A = arg / 10;
                int64_t B = arg % 10;
                return format("[{}->{}]", A, B);
            }

        default: return "[Invalid]";
    }
}



static Op parse_op(const string& input) {
    if (input == "[oct]") {
        return {Cmd::Octal, NULL};
    }
    if (input=="[bksp]") {
        return {Cmd::BackSpace, NULL};
    }

    if (input[1] == '*' ) {
        string value = input.substr(2, input.length() - 3);
        int64_t arg = stoll(value);
        return {Cmd::Multiply, arg};
    }

    if (input[1] == '/' ) {
        string value = input.substr(2, input.length() - 3);
        int64_t arg = stoll(value);
        return {Cmd::Divide, arg};
    }

    if (input[2] == '-') {
        int64_t A = (input[1] - '0');
        int64_t B = (input[4] - '0');
        int64_t arg = (A * 10) + B;
        return {Cmd::Replace, arg};
    }

    string value = input.substr(1, input.length() - 2);
    return {Cmd::Append, stoll(value)};

}



static vector<Op> parse_from_file(const string & raw_input) {

    string clean_input;
    ranges::copy_if(raw_input, back_inserter(clean_input),
     [](unsigned char c) {
         return !isspace(c);
     });
    vector<string> parts = split(clean_input, '[');
    parts.erase(parts.begin());
    for (string& p: parts) {
        print("\t {} -> ", p);
        string p_orig = p;
        p.insert(0,1,'[');
        println(" {}",p );
    }
    vector<Op> ops;
    ranges::transform(parts, back_inserter(ops), parse_op);
    return ops;
}

static void print_ops(const vector<Op> & ops) {
    print("ops: ");
    auto vs = ops | views::transform(
    [](const Op& op) {return to_string(op);}   );
    println("{}", vs);
}


static int64_t day05_part_1_line(const string& input) {
    vector<Op> ops = parse_from_file(input);

    print_ops(ops);


    return 0;
}


string day05_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;
    getline(in_file, input);
    int64_t result = day05_part_1_line(input);
    return to_string(result);
}


string day05_part_2(const string &filename) {
    ifstream in_file(filename);
    string input;
    getline(in_file, input);
    int64_t result = day05_part_1_line(input);
    return to_string(result);
}

bool day05_part1_test() {
    bool all_passed = true;
    {
        string filename = day_05_test_file;
        string a = day05_part_1(filename);
        size_t expected_result = 4268;
        bool passed = (a == to_string(expected_result));
        if (passed) {
            println("{}: -> {}   correct: true", filename, a);
        } else {
            print("{}: ->  {}    correct: false \t expected: {}", filename, a, expected_result);
            println();
        }
        all_passed = all_passed && passed;
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}


bool day05_part2_test() {
    bool all_passed = true;
    {
        string filename = day_05_test_file;
        string a = day05_part_2(filename);
        size_t expected_result = 4268;
        bool passed = (a == to_string(expected_result));
        if (passed) {
            println("{}: -> {}   correct: true", filename, a);
        } else {
            print("{}: ->  {}    correct: false \t expected: {}", filename, a, expected_result);
            println();
        }
        all_passed = all_passed && passed;
    }
    cout << "    ---------------------------------------------\n";
    return all_passed;
}

void day05() {
    cout << "Advent of Code, Day 05" << '\n';
    cout << "    ---------------------------------------------" << '\n';


#ifdef TEST

    day05_part1_test();

#else

    cout << "\t part 1: ";
    string filename_p1 = day_05_input_file;


    // string filename_p1 = day_05_test_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day05_part_1(filename_p1);

        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_1 << "\t";
        println("Execution time: {} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_05_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_05_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif


#ifdef TEST
    day05_part2_test();

#else
    cout << "\t part 2: ";
    string filename_p2 = day_05_input_file;


    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day05_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_2 << "\t";
        println("Execution time: {} μs", elapsed.count());
    }

    if (answer_part_2 != DAY_05_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_05_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout << "    ---------------------------------------------\n";
#endif
}
