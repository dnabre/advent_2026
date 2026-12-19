
#include "days.h"
#include "util.h"


// #define TEST

#ifndef TEST
constexpr string_view DAY_10_PART_1_ANSWER = "31990333440";
constexpr string_view DAY_10_PART_2_ANSWER = "705196800";
#endif

using i64 = int64_t;



constexpr char START_SYMBOL = '@';
constexpr char END_SYMBOL = 'S';
namespace {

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


    struct State {
        Coord p;
        int64_t steps = 0;
        State(Coord np) : p(np) {
        };
        State(Coord np, int64_t n) : p(np), steps(n) {
        };
    };
    struct State2 {
        vector<Coord> ps;
        int64_t steps = 0;
        int64_t priority = 0;
        State2(vector<Coord> pts) : ps(std::move(pts)) {
        }
        State2(vector<Coord> pts, int64_t ss, int64_t pr) : ps(std::move(pts)), steps(ss), priority(pr) {
        }
    };
    struct State2Compare {
        bool operator()(const State2 &a, const State2 &b) const {
            return a.priority > b.priority;
        }
    };

    vector<Coord> compass = {{-1, 0}, {0, 1}, {0, -1}, {1, 0},};
    vector<pair<Coord, string> > compass_d = {
        {{-1, 0}, "U"}, {{0, 1}, "R"},
        {{0, -1}, "L"}, {{1, 0}, "D"},
    };
}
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


static i64 search_p1(const vector<string> &grid, Coord c_start) {
    set<Coord> visited;
    State start = {c_start};
    deque<State> queue;
    queue.push_back(start);
    while (!queue.empty()) {
        State cur = queue.front();
        queue.pop_front();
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
            State ns = {np, cur.steps + 1,};
            queue.push_back(ns);
        }
    }
    return -1;
}




// Find shelter locations. Flood-fill from each to find its connected segment
// For shelter, find the shortest distance from each point
static map<Coord,i64> shelter_distance_map_field(const vector<string> &grid)
{
    const i64 rows = static_cast<i64>(grid.size());
    const i64 cols = static_cast<i64>(grid[0].size());
    map<Coord,i64> dist;
    vector<i64> d(rows * cols, -1);
    deque<Coord> q;
    for (i64 r = 0; r < rows; r++)
        for (i64 c = 0; c < cols; c++)
            if (grid[r][c] == END_SYMBOL) {
                d[r * cols + c] = 0;
                q.emplace_back(r, c);
            }
    while (!q.empty()) {
        Coord cur = q.front();
        q.pop_front();
        for (Coord o: compass) {
            Coord np = cur + o;
            if (!ok(np, grid) || d[np.r * cols + np.c] != -1) {
                continue;
            }
            d[np.r * cols + np.c] = d[cur.r * cols + cur.c] + 1;
            dist[np] = dist[cur] + 1;
            q.push_back(np);
        }
    }
    return dist;
}

static int64_t search_p2(const vector<string> &grid, const vector<Coord> &coords) {

    // max distnace of point in input to its shelter
    map<Coord,i64> dist_map = shelter_distance_map_field(grid);

    auto h = [&](const vector<Coord> &ps) {
        i64 m = 0;
        for (const Coord &p: ps) {
            m = max(m, dist_map[p]);
        }
        return m;
    };
    priority_queue<State2, vector<State2>, State2Compare> pq;
    map<vector<Coord>, i64> best; // keep track of best found for every state

    best[coords] = 0; // out best starts at nothing

    pq.emplace(coords, 0, h(coords));

    while (!pq.empty()) {
        State2 cur = pq.top();
        pq.pop();

        // We have found a better path since this entry was created, trash it
        if (cur.steps > best[cur.ps]) {
            continue;
        }

        // heuristic is only zero when robots are all in shelters
        if (h(cur.ps) == 0) {
            return cur.steps;
        }

        for (Coord o: compass) {
            vector<Coord> np;
            np.reserve(cur.ps.size());
            bool moved = false;
            for (const Coord &old: cur.ps) {
                Coord nc = old + o;
                if (ok(nc, grid)) {
                    moved = true;
                    np.push_back(nc);
                } else {
                    np.push_back(old);
                }
            }
            // if every robot dumped into a wall, move on
            if (!moved) {
                continue;
            }
            i64 ng = cur.steps + 1; // new distance from start to here
            // string k = state_key(np, cols);
            // try to store cost
            auto [it, inserted] = best.try_emplace(np, ng);
            if (!inserted) {        // we couldn't insert because we have previous cost
                if (it->second <= ng) {
                    continue; // previous cost is better, so don't mess with it
                }
                it->second = ng; // out cost is better, store it
            }
            i64 f = ng + h(np); // spend cost + estimated remaining cost (per h)
            pq.emplace(std::move(np), ng, f);
        }
    }
    return -1;
}



string day10_part_1(const string &filename) {
    i64 step_product = 1;
    auto all_grids = multi_array2DFromFile(filename);
    for (auto grid: all_grids) {
        i64 rows = static_cast<i64>(grid.size());
        i64 cols = static_cast<i64>(grid[0].size());
        vector<Coord> robots;
        vector<Coord> shelters;
        for (i64 r = 0; r < rows; r++) {
            for (i64 c = 0; c < cols; c++) {
                char ch = grid[r][c];
                if (ch == START_SYMBOL) {
                    robots.emplace_back(r, c);
                }
                if (ch == END_SYMBOL) {
                    shelters.emplace_back(r, c);
                }
            }
        }
        i64 step_sum = 0;
        for (Coord p: robots) {
            if (i64 steps = search_p1(grid, p); steps == -1) {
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
    i64 step_product = 1;
    vector<vector<string>> all_grids = multi_array2DFromFile(filename);

    for (vector<string> grid: all_grids)
    {
        i64 rows = static_cast<i64>(grid.size());
        i64 cols = static_cast<i64>(grid[0].size());
        vector<Coord> robots;
        vector<Coord> shelters;
        for (i64 r = 0; r < rows; r++) {

            for (i64 c = 0; c < cols; c++) {

                char ch = grid[r][c];
                if (ch == START_SYMBOL) {
                    robots.emplace_back(r, c);
                }
                if (ch == END_SYMBOL) {
                    shelters.emplace_back(r, c);
                }
            }
        }



        i64 step_sum = 0;
        if (i64 steps = search_p2(grid, robots); steps == -1) {
            println("\tsearch from {} to \'{}\' failed", robots, END_SYMBOL);
            return "error";
        } else {
            step_sum += steps;
        }
        step_product *= step_sum;
    }
    return to_string(step_product);
}

bool day10_part1_test() {
    println("\n testing part 1:");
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
    println("\n testing part 2:");
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_10_tests_p2)
        // auto [filename, expected_result] = day_10_tests_p2[0];
        {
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
    // day10_part1_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_10_p1_input_file;
    string answer_part_1;
    {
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
    string filename_p2 = day_10_p2_input_file;
    string answer_part_2;
    {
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
