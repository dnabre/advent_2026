#include <iterator>
#include "days.h"
#include "util.h"
using i64 = int64_t;
constexpr string_view DAY_09_PART_1_ANSWER = "8126432078";
constexpr string_view DAY_09_PART_2_ANSWER = "8780638291";


#define TEST

static constexpr string_view to_glyph(char c) {
    switch (c) {
        case '#': return "■";
        case '.': return ".";
        case '|': return "│";
        case '-': return "─";
        case 'F': return "┌";
        case '7': return "┐";
        case 'L': return "└";
        case 'J': return "┘";
        default: return "?";
    }
}
namespace {
    struct Coord {
        i64 r;
        i64 c;
        Coord(i64 i_r, i64 i_c) : r(i_r), c(i_c) {
        }
        Coord operator+(const Coord &other) const {
            return {static_cast<i64>(r + other.r), static_cast<i64>(c + other.c)};
        }
    };
    struct Grid {
        string tiles;
        i64 width = 0;
        i64 height = 0;
        char outside = '#';
        static Grid parse(const string &filename) {
            Grid ret;
            vector<string> grid = array2DFromFile(filename);
            ret.tiles.reserve(grid.size() * grid[0].size());
            for (const string &line: grid) {
                ret.width = std::max(ret.width, static_cast<i64>(line.size()));
                for (char ch: line) {
                    ret.tiles.push_back(ch);
                }
                ret.height++;
            }
            ret.tiles.shrink_to_fit();
            return ret;
        }
         size_t count_non_blocks() {
            size_t count = 0;
            for (char ch: tiles) {
                if (ch != '#') {
                    count++;
                }
            }
            return count;
        }
        char &operator()(i64 x, i64 y) {
            if (
                (x >= 0) &&
                (x < width) &&
                (y >= 0) &&
                (y < height)) {
                return tiles[y * width + x];
            } else {
                return outside;
            }
        }
        void print_grid(bool fancy=false) {
            for (i64 y = 0; y < height; y++) {
                for (i64 x = 0; x < width; x++) {
                    char ch = (*this)(x, y);
                    if (fancy) {
                        print("{}", to_glyph(ch));
                    } else {
                        print("{}", ch);
                    }
                }
                println();
            }
        }
    };

    enum Dir : uint8_t {
        // enum class not used so direction bit-flags are very short
        N = 1, E = 2, S = 4, W = 8
    };

    struct Direction_Offset {
        uint8_t dir, back;
        i64 dx, dy;
    };
    constexpr Direction_Offset OPPOSING_LINKS[]{
        {N, S, 0, -1},
        {S, N, 0, 1},
        {W, E, -1, 0},
        {E, W, 1, 0},
    };

    constexpr array<pair<char, i64>, 6> TRACE_SYMBOL_COST{
        {
            {'|', 2},
            {'-', 3},
            {'F', 5},
            {'7', 7},
            {'L', 11},
            {'J', 13}
        }
    };

    constexpr string TRACE_OPTIONS = "|-LJ7F";

}
template<>
struct std::formatter<Coord> {
    static constexpr auto parse(std::format_parse_context &ctx) {
        return ctx.begin();
    }
    template<typename FormatContext>
    auto format(const Coord &coord, FormatContext &ctx) const {
        return std::format_to(
            ctx.out(), "({}, {})", coord.r, coord.c
        );
    }
};


static constexpr uint8_t parse(char c) {
    switch (c) {
        case '|': return N | S;
        case '-': return E | W;
        case 'L': return N | E;
        case 'J': return N | W;
        case '7': return S | W;
        case 'F': return S | E;
        case '.': return N | E | S | W;
        default: return 0;
    }
}


static pair<uint8_t, uint8_t> links(Grid &g, i64 x, i64 y) {
    uint8_t allowed = 0;
    uint8_t required = 0;
    for (auto [dir, back, dx, dy]: OPPOSING_LINKS) {
        const char ch = g(x + dx, y + dy);
        if (!(parse(ch) & back)) {
            // can't link to us
            continue;
        }
        allowed |= dir;
        if (ch != '.') {
            // must link to us
            required |= dir;
        }
    }
    return {allowed, required};
}
static vector<char> candidates(Grid &g, i64 x, i64 y) {
    const auto [allowed, required] = links(g, x, y);
    vector<char> cands;
    for (char ch: TRACE_OPTIONS) {
        const uint8_t need = parse(ch);
        if ((need & allowed) == need && (need & required) == required) {
            cands.push_back(ch);
        }
    }
    return cands;
}


static i64 tally_board(Grid &grid) {
    i64 result = 0;
    for (i64 y = 0; y < grid.height; ++y) {
        for (i64 x = 0; x < grid.width; ++x) {
            for (const auto &[symbol, value]: TRACE_SYMBOL_COST) {
                if (symbol == grid(x, y)) {
                    result += value * (y + 1 + 1'000 * x);
                    break;
                }
            }
        }
    }
    return result;
}
static void deduce(Grid& grid) {
    bool changed;
    do {
        changed = false;
        for (i64 y = 0; y < grid.height; y++) {
            for (i64 x = 0; x < grid.width; x++) {
                if (grid(x, y) == '.') {
                    vector<char> cans = candidates(grid, x, y);
                    if (cans.size() == 1) {
                        grid(x, y) = cans.front();
                        changed = true;
                    }
                }
            }
        }
    } while (changed);
}







string day09_part_1(const string &filename) {
    Grid grid = Grid::parse(filename);
    deduce(grid);
    i64 answer = tally_board(grid);
    return to_string(answer);
}
string day09_part_2(const string &filename) {
    Grid grid = Grid::parse(filename);
    size_t target_len = grid.count_non_blocks();
    println("target_len: {}  blocks: {}", target_len, (grid.height * grid.width) - target_len    );

    solve(grid,target_len);

    i64 answer = tally_board(grid);
    return to_string(answer);
}
bool day09_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_09_tests_p1) {
            string a = day09_part_1(filename);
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
bool day09_part2_test() {
    bool all_passed = true;
    {
        // for (auto [filename, expected_result]: day_09_tests_p2)
            auto [filename, expected_result] =  day_09_tests_p2[0];
            {
            string a = day09_part_2(filename);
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
void day09() {
    cout << "Advent of Code, Day 09" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    // day09_part1_test();
#else
    // cout.width(ANSWER_FIELD_WIDTH);
    // cout << std::right << "part 1: ";
    // string filename_p1 = day_09_p1_input_file;
    // string answer_part_1; {
    //     auto start = chrono::steady_clock::now();
    //     answer_part_1 = day09_part_1(filename_p1);
    //     auto end = chrono::steady_clock::now();
    //     cout.width(ANSWER_FIELD_WIDTH);
    //     cout << std::right << answer_part_1;
    //     print_execution_time(start, end);
    // }
    // if (answer_part_1 != DAY_09_PART_1_ANSWER) {
    //     cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_09_PART_1_ANSWER
    //             << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    // }
#endif
#ifdef TEST
    day09_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_09_p2_input_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day09_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        print_execution_time(start,end);
    }
    if (answer_part_2 != DAY_09_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_09_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
