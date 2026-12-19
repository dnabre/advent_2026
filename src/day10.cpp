#include <ostream>
#include <ranges>
#include <format>
#include "days.h"
#include "util.h"
constexpr string_view DAY_10_PART_1_ANSWER = "31990333440";
constexpr string_view DAY_10_PART_2_ANSWER = "33,41";
// #define TEST
using i64 = int64_t;
constexpr char START_SYMBOL = '@';
constexpr char END_SYMBOL = 'S';
namespace {
    struct Coord {
        i64 r;
        i64 c;
        Coord(i64 i_r, i64 i_c) {
            r = i_r;
            c = i_c;
        }
        Coord operator+(const Coord &other) const {
            return {r + other.r, c + other.c};
        }
        friend bool operator==(const Coord &lhs, const Coord &rhs) {
            return lhs.r == rhs.r
                   && lhs.c == rhs.c;
        }
        friend bool operator!=(const Coord &lhs, const Coord &rhs) {
            return !(lhs == rhs);
        }
        friend bool operator<(const Coord &lhs, const Coord &rhs) {
            if (lhs.r < rhs.r)
                return true;
            if (rhs.r < lhs.r)
                return false;
            return lhs.c < rhs.c;
        }
        friend bool operator<=(const Coord &lhs, const Coord &rhs) {
            return !(rhs < lhs);
        }
        friend bool operator>(const Coord &lhs, const Coord &rhs) {
            return rhs < lhs;
        }
        friend bool operator>=(const Coord &lhs, const Coord &rhs) {
            return !(lhs < rhs);
        }
    };
    struct State {
        Coord p;
        i64 steps = 0;
        State(Coord np) : p(np) {
        };
        State(Coord np, i64 n) : p(np), steps(n) {
        };
    };
}
vector<Coord> compass = {{-1, 0}, {0, 1}, {0, -1}, {1, 0},};
template<>
struct std::formatter<Coord> : std::formatter<std::string> {
    template<typename FormatContext>
    auto format(Coord const &coord, FormatContext &ctx) const {
        return std::format_to(
            ctx.out(), "({}, {})", coord.r, coord.c
        );
    }
};
template<typename T, typename Alloc>
struct std::formatter<std::vector<T, Alloc> >
        : std::range_formatter<T> {
};
static bool ok(Coord np, const vector<string> &grid) {
    if ((np.r < 0)
        || (np.c < 0)
        || (np.r >= static_cast<i64>(grid.size()))
        || (np.c >= static_cast<i64>(grid[0].size()))) {
        return false;
    }
    if (grid[np.r][np.c] == '#') {
        return false;
    }
    return true;
}
static i64 search(const vector<string> &grid, Coord c_start) {
    int64_t rows = static_cast<int64_t>(grid.size());
    int64_t cols = static_cast<int64_t>(grid[0].size());
    set<Coord> visited;
    State start = {c_start};
    deque<State> queue;
    queue.push_back(start);
    while (!queue.empty()) {
        State cur = queue.front();
        queue.pop_front();
        // expand State cur
        for (Coord o: compass) {
            Coord np = cur.p + o;
            if (visited.contains(np)) {
                continue;
            }
            if (!ok(np, grid)) {
                continue;
            }
            if (grid[np.r][np.c] == END_SYMBOL) {
                return cur.steps + 1;
            }
            visited.insert(np);
            State ns = {np, cur.steps + 1};
            queue.push_back(ns);
        }
    }
    return -1;
}
string day10_part_1(const string &filename) {
    i64 step_product = 1;
    i64 g_count=0;
    auto all_grids = multi_array2DFromFile(filename);

    for (auto grid: all_grids) {
        g_count++;
        int64_t rows = static_cast<int64_t>(grid.size());
        int64_t cols = static_cast<int64_t>(grid[0].size());

        vector<Coord> robots;
        vector<Coord> shelters;
        for (i64 r = 0; r < rows; r++) {
            for (i64 c = 0; c < cols; c++) {
                char ch = grid[r][c];
                if (ch == START_SYMBOL) {
                    robots.push_back(Coord{r, c});
                }
                if (ch == END_SYMBOL) {
                    shelters.push_back(Coord{r, c});
                }

            }

        }

        i64 step_sum = 0;
        for (Coord p: robots) {
            if (i64 steps = search(grid, p); steps == -1) {
                // println("\tsearch from {} to \'{}\' failed", p, END_SYMBOL);
                return "error";
            } else {
                // println("\tsearch from {} to \'{}\': {}", p, END_SYMBOL, steps);
                step_sum += steps;
            }
        }
        step_product *= step_sum;
    }
    return to_string(step_product);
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
            string a = day10_part_2(filename);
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
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day10_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        print_execution_time(start, end);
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
        print_execution_time(start, end);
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
