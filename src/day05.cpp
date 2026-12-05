#include <algorithm>

#include "days.h"
#include "util.h"

#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <set>

#include "input_files.h"


constexpr string_view DAY_05_PART_1_ANSWER = "21665";
constexpr string_view DAY_05_PART_2_ANSWER = "40020712";

constexpr int64_t MAX_DISPLAY_VALUE = 9999;

// #define TEST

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


static Op parse_op(const string &input) {
    if (input == "[oct]") {
        return {Cmd::Octal, NULL};
    }
    if (input == "[bksp]") {
        return {Cmd::BackSpace, NULL};
    }

    if (input[1] == '*') {
        string value = input.substr(2, input.length() - 3);
        int64_t arg = stoll(value);
        return {Cmd::Multiply, arg};
    }

    if (input[1] == '/') {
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


static vector<Op> parse_from_file(const string &raw_input) {
    string clean_input;
    ranges::copy_if(raw_input, back_inserter(clean_input),
                    [](unsigned char c) {
                        return !isspace(c);
                    });
    vector<string> parts = split(clean_input, '[');
    parts.erase(parts.begin());
    for (string &p: parts) {
        string p_orig = p;
        p.insert(0, 1, '[');
    }
    vector<Op> ops;
    ranges::transform(parts, back_inserter(ops), parse_op);
    return ops;
}

static void print_ops(const vector<Op> &ops) {
    // print("ops: ");
    auto vs = ops | views::transform(
                  [](const Op &op) { return to_string(op); });
    println("{}", vs);
}

static int64_t replace_op(int64_t acc, int64_t A, int64_t B) {
    // doing Replace numerically instead of via string manipulation will be a lot
    // faster. I assume we'll likely be running all the ops a LOT for part 2.
    int64_t new_acc = 0;
    int64_t place_scaler = 1;

    do {
        int64_t digit = acc % 10;
        if (digit == A) {
            digit = B;
        }

        new_acc += digit * place_scaler;
        place_scaler *= 10;
        acc /= 10;
    } while (acc > 0);

    return new_acc;
}


static int64_t oct_op(int64_t acc) {
    // like replace_op, could use standard string<->integer functions to convert bases
    // but the intermediate string would add overhead
    int64_t new_acc = 0;
    int64_t place_scaler = 1;

    do {
        new_acc += (acc % 8) * place_scaler;
        place_scaler *= 10;
        acc = acc / 8;
    } while (acc > 0);
    return new_acc;
}


int64_t run_op(const Op &op, int64_t acc) {
    int64_t arg = op.second;

    switch (op.first) {
        case Cmd::Append:
            return (acc * 10) + arg;
        case Cmd::Multiply:
            return acc * arg;
        case Cmd::Divide:
            if (acc == 0) {
                return 0;
            } else {
                return acc / arg;
            }
        case Cmd::Replace: {
            int64_t A = arg / 10;
            int64_t B = arg % 10;
            return replace_op(acc, A, B);
        }
        case Cmd::Octal:
            return oct_op(acc);

        case Cmd::BackSpace: {
            return acc / 10;
        }
    }
}

static int64_t evaluate_step(const vector<Op> &ops) {
    int64_t acc = 0;
    for (Op op: ops) {
        acc = run_op(op, acc);
    }
    return acc;
}


static std::vector<std::vector<Op> > generate(const std::vector<Op> &ops) {
    vector<vector<Op> > possible_seqs;
    vector<Op> sequence;

    auto recurse = [&](auto &&self, size_t remaining) -> void {
        if (!sequence.empty()) {
            possible_seqs.push_back(sequence);
        }

        if (remaining == 0) {
            return;
        }

        for (const Op &op: ops) {
            sequence.push_back(op);
            self(self, remaining - 1);
            sequence.pop_back();
        }
    };
    recurse(recurse, 3);
    return possible_seqs;
}

static void generate_sequences(
    const std::vector<Op> &ops,
    std::vector<Op> &current,
    std::vector<std::vector<Op> > &all_sequences,
    int remaining) {
    if (!current.empty())
        all_sequences.push_back(current);

    if (remaining == 0)
        return;

    for (const Op &op: ops) {
        current.push_back(op);
        generate_sequences(ops, current, all_sequences, remaining - 1);
        current.pop_back();
    }
}

unordered_set<int64_t> generate_part2(const std::vector<Op> &ops) {

    unordered_set<int64_t> values;
    values.insert(0);
    std::vector<std::vector<Op> > all_sequences;
    std::vector<Op> current;
    bool changed = true;
    while (changed) {
        changed=false;
        // println("top of loop. values.size(): {}", values.size());
        // if (values.size() < 15) {
        //     println("\tvalues: {}", values);
        // }
        changed = false;
        for (const Op &op: ops) {
            for (int64_t v: values) {
                int64_t new_value = run_op(op, v);
                if ((v == new_value) || values.contains((new_value))) {
                    continue;
                }
                if (new_value > MAX_DISPLAY_VALUE) {
                    continue;
                }
                values.insert(new_value);
                changed=true;
            }
        }
    }

    return values;
}


static int64_t evalute_seq(const vector<Op> &op_list) {
    int64_t acc = 0;
    for (Op op: op_list) {
        acc = run_op(op, acc);
    }
    return acc;
}


static int64_t day05_part_1_line(const string &input) {
    vector<Op> ops = parse_from_file(input);

    std::vector<std::vector<Op> > poss = generate(ops);
    unordered_set<int64_t> values;
    map<int64_t, vector<Op>*> r_map;
    for (vector<Op> op_list: poss) {
        int64_t acc = evalute_seq(op_list);
        values.insert(acc);

    }

    int64_t sum=0;
    for (int64_t v : values) {
        sum += v;
    }
    return sum;
}

static int64_t day05_part_2_line(const string &input) {
    vector<Op> ops = parse_from_file(input);
    println("jumping to generate_part2(ops)");
    unordered_set<int64_t> values = generate_part2(ops);

    // print_ops(ops);
    // println("------------------------------------------");
    // std::vector<std::vector<Op> > poss = generate(ops);
    // unordered_set<int64_t> values;

    // for (vector<Op> op_list: poss) {
    //     int64_t acc = evalute_seq(op_list);
    //     values.insert(acc);
    //
    // }
    // println("------------------------------------------");
    // println("found {} possibles sequences", poss.size());

    int64_t sum = 0;
    for (int64_t v: values) {
        sum += v;
    }
    return sum;
}


string day05_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;
    getline(in_file, input);
    int64_t result = day05_part_1_line(input);
    return to_string(result);
}


string day05_part_2(const string &filename) {
    /*
     *  For part 2 we let an unlimited number of buttons be pressed.
     *
     *  The main limitation to keep from going on forever to is to stop expanding a sequence
     *  if adding an operators would increase its value beyond 9999 (four digits).
     *
     *  In order to do this cut off, we need to keep a running value for every sequence. So
     *  we can compare its value up to this point with the value after adding an operator.
     *  If the change will push it over 9999, we discard the new sequence - stopping a branch
     *  from expanding.
     *
     *  While not explicitly laid out, since we only care about finding distinct values (or more
     *  precisely their sum), we don't care about a new sequence that has the same value as its
     *  parent. A special case of this is when it evaluates to zero. This implicit restriction
     *  keep us from generating an infinite run of [bksp].
     *
     *  This may yield a big simplification of the algorithm. A two op sequence and 2,000 op sequence,
     *  that evaluate to the same thing are operationally identical. So we just need to carry a set of
     *  discovered values, and see the effect of applying an op to every value in it.
     */


    ifstream in_file(filename);
    string input;
    getline(in_file, input);
    int64_t result = day05_part_2_line(input);
    return to_string(result);
}

bool day05_part1_test() {
    bool all_passed = true;
    {
        string filename = day_05_test_file_01;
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
        string filename = day_05_test_file_02;
        string a = day05_part_2(filename);
        size_t expected_result = 35332647;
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
