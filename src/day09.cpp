
#include <iterator>

#include "days.h"
#include "util.h"
using i64 = int64_t;

constexpr string_view DAY_09_PART_1_ANSWER = "8126432078";
constexpr string_view DAY_09_PART_2_ANSWER = "8780638291";


// #define TEST

constexpr std::string_view to_glyph(char c) {
    switch (c) {
        case '#': return "■";
        case '.': return ".";
        case '|': return "│";
        case '-': return "─";
        case 'F': return "┌";
        case '7': return "┐";
        case 'L': return "└";
        case 'J': return "┘";
        default:  return "?";
    }
}






    struct Coord {
        i64 r;
        i64 c;
        Coord(i64 i_r, i64 i_c):r(i_r), c(i_c) {}
        Coord operator+(const Coord &other) const {
            return {static_cast<i64>(r + other.r),static_cast<i64>( c + other.c)};
        }

        friend bool operator<(const Coord &lhs, const Coord &rhs) {
            if (lhs.r < rhs.r)
                return true;
            if (rhs.r < lhs.r)
                return false;
            return lhs.c < rhs.c;
        }

    };

    template<>
    struct std::formatter<Coord> {
        constexpr auto parse(std::format_parse_context& ctx) {
            return ctx.begin();
        }

        template<typename FormatContext>
        auto format(const Coord& coord, FormatContext& ctx) const {
            return std::format_to(
                ctx.out(), "({}, {})", coord.r, coord.c
            );
        }
    };

const vector<pair<char,i64>> TRACE_TIMES= {{'|', 2},{'-', 3},{'F', 5},{'7', 7},{'L', 11},{'J', 13}};
static vector<Coord> dir_offset = {{-1, 0},{1, 0}, {0, -1}, {0, 1}, };
vector<pair<Coord, string> > compass_d = {
    {{-1, 0}, "U"}, {{1, 0}, "D"} ,   {{0, -1}, "L"},{{0, 1}, "R"}

};


    vector<pair<Coord, string> > compass_d2 = {
        {{-1, 0}, "U"}, {{0, 1}, "R"},
        {{0, -1}, "L"}, {{1, 0}, "D"},
    };
    string all_dirs =  "UDLR";

    struct Grid {
        string tiles;
        i64 width =0;
        i64 height =0;
        char outside ='#';

        static Grid parse(const string& filename) {
            Grid ret;
            vector<string> grid = array2DFromFile(filename);
            for (string line : grid) {
                ret.width = std::max(ret.width, static_cast<i64>(line.size()));
                for (char ch : line) {
                    ret.tiles.push_back(ch);
                }
                ret.height++;
            }
            return ret;

        }
        char& operator()(i64 x, i64 y){
            if(
                (x >= 0) &&
                (x < width) &&
                (y >= 0) &&
                (y < height)){
                return tiles[y*width+x];
            }else{
                return outside;
            }
        }
        void print_grid() {
            for (i64 y=0; y < height; y++) {
                for (i64 x=0; x < width; x++) {
                    char ch = (* this)(x,y);
                    print("{}", to_glyph(ch));
                    // print("{}", ch);
                }
                println();
            }
        }
    };

    struct Tile {
        Coord p;
        char g_char;
        set<char> link_to;
        Tile(Coord pp, char ch):p(pp),g_char(ch) {
            std::ranges::copy(all_dirs, std::inserter(link_to, link_to.end()));
        }
        void print_tile() {

            println("{}={}  @ {} , links to {}",g_char, to_glyph(g_char), p, link_to);
            // std::println("{}", p);
        }
    };














    struct Trace {
        char symbol;
        array<bool, 4> connections;
        size_t value;
    };

struct trace_t {
    char tile;
    bool up, down, left, right;
};

trace_t traces[] = {
    { '7', 0, 1, 1, 0 },
    { 'F', 0, 1, 0, 1 },
    { 'J', 1, 0, 1, 0 },
    { 'L', 1, 0, 0, 1 },
    { '|', 1, 1, 0, 0 },
    { '-', 0, 0, 1, 1 }
};



constexpr array<Trace, 6> TRACES{{
    {'|', {true,  false, true,  false}, 2},
    {'-', {false, true,  false, true }, 3},
    {'F', {false, true,  true,  false}, 5},
    {'7', {false, false, true,  true }, 7},
    {'L', {true,  true,  false, false}, 11},
    {'J', {true,  false, false, true }, 13}
}};



static i64 tally_board(Grid& grid) {
    size_t result = 0;
    for (i64 y = 0; y < grid.height; ++y) {
        for (i64 x = 0; x < grid.width; ++x) {
            for (const auto &trace: TRACES) {
                if (trace.symbol == grid(x,y)) {
                    result += trace.value * (y + 1 + 1'000 * x);
                    break;
                }
            }
        }
    }

    return result;
}


enum Dir : uint8_t { N = 1, E = 2, S = 4, W = 8 };



bool coonection_allowed(char neighbour, bool expected, bool actual) {
    if(neighbour == '.'){
        return true;
    }
    return expected == actual;
}



constexpr  string TRACE_OPTIONS = "|-LJ7F";

constexpr uint8_t parse(char c) {
    switch (c) {
        case '|': return N | S;
        case '-': return E | W;
        case 'L': return N | E;
        case 'J': return N | W;
        case '7': return S | W;
        case 'F': return S | E;
        case '.': return N | E | S | W;
        default:  return 0;
    }
}
struct Step { uint8_t dir, back; int dx, dy; };

constexpr Step steps[]{
    {N, S,  0, -1},
    {S, N,  0,  1},
    {W, E, -1,  0},
    {E, W,  1,  0},
};

constexpr char to_symbol(uint8_t mask) {
    switch (mask) {
        case N | S: return '|';
        case E | W: return '-';
        case N | E: return 'L';
        case N | W: return 'J';
        case S | W: return '7';
        case S | E: return 'F';
        case N | E | S | W: return '.';
        default:
            println("\n to_symbol( is unknown");
            return '?';   // 0, 1 or 3 connections
    }
}



pair<uint8_t,uint8_t> links(Grid& g, i64 x, i64 y) {
    uint8_t allowed = 0;
    uint8_t required = 0;
    // Links result;
    for (auto [dir, back, dx, dy] : steps) {
        const char ch = g(x + dx, y + dy);
        if (!(parse(ch) & back)) continue;      // can't link to us
        allowed |= dir;
        if (ch != '.') required |= dir;  // must link to us
    }
    return pair(allowed, required);
}


vector<char> candidates(Grid& g, i64 x, i64 y) {
    const auto [allowed, required] = links(g, x, y);
    vector<char> cands;

        for (char ch : TRACE_OPTIONS) {
        const uint8_t need = parse(ch);
        if ((need & allowed) == need && (need & required) == required) {
            cands.push_back(ch);
        }
    }
    return cands;
}




uint8_t connections(Grid& g, i64 x, i64 y) {
    uint8_t mask = 0;
    if (parse(g(x, y - 1)) & S) mask |= N;  // above reaches down
    if (parse(g(x, y + 1)) & N) mask |= S;  // below reaches up
    if (parse(g(x - 1, y)) & E) mask |= W;  // left reaches right
    if (parse(g(x + 1, y)) & W) mask |= E;  // right reaches left
    return mask;
}

vector<char> candidates0(Grid& g, i64 x, i64 y) {
    const uint8_t allowed = connections(g,x,y);
    uint8_t required = allowed;
    if (g(x, y - 1) == '.') {required &= ~N;}
    if (g(x, y + 1) == '.') {required &= ~S;}
    if (g(x - 1, y) == '.') {required &= ~W;}
    if (g(x + 1, y) == '.') {required &= ~E;}



    vector<char> cands;
    for (char ch : string_view{"|-LJ7F"}) {
        const uint8_t need = parse(ch);
        if ((need & allowed) == need && (need & required) == required) {
            cands.push_back(ch);
        }
    }
    return cands;
}

string day09_part_1(const string &filename) {
    Grid grid = Grid::parse(filename);

    i64 height = grid.height;
    i64 width = grid.width;

    for (i64 y=0; y < height; y++) {
        for (i64 x=0; x < width; x++) {
            char ch = grid(x,y);
            // print("{}", to_glyph(ch));
            // print("{}", ch);
            // Coord pp(r,c);
            // tiles[r].emplace_back(pp,ch);
        }
        // println();


        bool changed;
        do {
            changed = false;
            for (i64 y=0; y < grid.height; y++) {
                for (i64 x=0; x < grid.width; x++) {
                    if (grid(x,y) == '.') {
                        vector<char> cans = candidates(grid,x,y);

                        if (cans.size() == 1) {
                            grid(x,y) = cans.front();
                            changed =true;
                        }

                    }
                }
            }



        }   while (changed);
        //     println();
        //
        //
        //     grid.print_grid();
        //
        // println();








        i64 answer = tally_board(grid);
        return to_string(answer);
    }
}



string day09_part_2(const string &filename) {
    ifstream in_file(filename);
    string input;
    string answer = "empty";
    return answer;
}

bool day09_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_09_tests_p1)
        // auto [filename, expected_result] = day_09_tests_p1[0];
        {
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
        for (auto [filename, expected_result]: day_09_tests_p2) {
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


void day09() {
    cout << "Advent of Code, Day 09" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    day09_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_09_p1_input_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day09_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        print_execution_time(start,end);
    }
    if (answer_part_1 != DAY_09_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_09_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif
#ifdef TEST
    // day09_part2_test();
#else
    // cout.width(ANSWER_FIELD_WIDTH);
    // cout << std::right << "part 2: ";
    // string filename_p2 = day_09_p2_input_file;
    // string answer_part_2; {
    //     auto start = chrono::steady_clock::now();
    //     answer_part_2 = day09_part_2(filename_p2);
    //     auto end = chrono::steady_clock::now();
    //     cout.width(ANSWER_FIELD_WIDTH);
    //     cout << std::right << answer_part_2;
    //     print_execution_time(start,end);
    // }
    // if (answer_part_2 != DAY_09_PART_2_ANSWER) {
    //     cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_09_PART_2_ANSWER
    //             << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    // }
    // cout.width(BAR_FIELD_WIDTH);
    // cout << std::right << "------------------------------------------------------------------------------------------"
    //         << endl;
#endif
}
