#include <algorithm>
#include <ostream>
#include <ranges>
#include <format>
#include <queue>
#include <unordered_map>
#include "days.h"
#include "util.h"
constexpr string_view DAY_10_PART_1_ANSWER = "31990333440";
constexpr string_view DAY_10_PART_2_ANSWER = "705196800";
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
        i64 L2(const Coord &other) const {
            return abs(r - other.r) + abs(c - other.c);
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
    struct State2 {
        vector<Coord> ps;
        i64 steps = 0;
        i64 priority = 0;
        State2(vector<Coord> pts) : ps(std::move(pts)) {
        }
        State2(vector<Coord> pts, i64 ss, i64 pr) : ps(std::move(pts)), steps(ss), priority(pr) {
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
bool ok2(const vector<Coord> &np, const vector<string> &grid) {
    for (Coord p: np) {
        if (!ok(p, grid)) {
            return false;
        }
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
static Coord find_shelter_from(const vector<string> &grid, Coord c_start) {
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
                return np;
            }
            visited.insert(np);
            State ns = {np, cur.steps + 1,};
            queue.push_back(ns);
        }
    }
    return c_start;
}




// Find shelter locations. Flood-fill from each to find its connected segment
// For shelter, find the shortest distance from each point in segment to it
// back into vector

//static vector<i64> shelter_distance_field(const vector<string> &grid)
static map<Coord,i64> shelter_distance_map_field(const vector<string> &grid)
{
    const i64 rows = grid.size();
    i64 cols = grid[0].size();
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

static i64 search_p2(const vector<string> &grid, const vector<Coord> &coords) {
    i64 rows = grid.size();
    i64 cols = grid[0].size();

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

    pq.push({coords, 0, h(coords)});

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
            pq.push({std::move(np), ng, f});
        }
    }
    return -1;
}


static i64 search_p2_o(const vector<string> &grid, const vector<Coord> &coords, const vector<Coord> &shelters) {
    set<vector<Coord> > visited;
    State2 start = {coords, 0, 0};
    // deque<State2> queue;
    std::priority_queue<State2, std::vector<State2>, State2Compare> pq;
    pq.push(start);
    // queue.push_back(start);
    i64 processed_count = 0;
    while (!pq.empty()) {
        processed_count++;
        // println("queue length: {}, visited: {}", queue.size(), visited.size());
        State2 cur = pq.top();
        pq.pop();
        // queue.pop_front();
        for (Coord o: compass) {
            // for (pair<Coord, string> q: compass_d) {
            // Coord o = q.first;
            // string dir = q.second;
            // println("expanding from {}",o );
            vector<Coord> np;
            bool moved = false;
            for (Coord old: cur.ps) {
                Coord new_coord = old + o;
                if (ok(new_coord, grid)) {
                    moved = true;
                    np.push_back(new_coord);
                } else {
                    np.push_back(old);
                }
            }
            if (!moved) {
                continue;
            }
            if (visited.contains(np)) {
                continue;
            }
            bool all_home = true;
            for (size_t i = 0; i < np.size(); i++) {
                if (np[i] != shelters[i]) {
                    all_home = false;
                    break;
                }
            }
            // print("Checking if everybody home:  ");
            // for (Coord hp: np) {
            //     bool is_home = (grid[hp.r][hp.c] == END_SYMBOL);
            //     // print(" {}:{}, ", hp, is_home);
            //     all_home = all_home && is_home;
            // }
            // println("\t\t  everybody? {}", all_home);
            if (all_home) {
                // println("everyone is home");
                // string n_debug = cur.debug + dir;
                // println("\t moves: {} \t\t {}", n_debug, n_debug.size());
                println("\t p: {} \t", processed_count);
                return cur.steps + 1;
            }
            visited.insert(np);
            i64 estimate_distance_left = np[0].L2(shelters[0]);
            for (size_t i = 1; i < np.size(); i++) {
                i64 l2 = np[i].L2(shelters[i]);
                estimate_distance_left = min(estimate_distance_left, l2);
            }
            State2 ns = {np, cur.steps + 1, cur.steps + 1 + estimate_distance_left};
            pq.push(ns);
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
    auto all_grids = multi_array2DFromFile(filename);
    size_t gcount = 0;
    for (auto grid: all_grids)
    // auto grid = all_grids[0];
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
        // println("grid[{}], rows: {} \t cols: {} \t robots: {}", gcount, rows, cols, robots.size());
        // vector<Coord> shelters_for_each;
        // for (Coord r_start: robots) {
        //     Coord sh = find_shelter_from(grid,r_start);
        //     println("\t found shelter {} for robot {}", sh, r_start);
        //     shelters_for_each.emplace_back(sh);
        // }
        i64 step_sum = 0;
        // println("\nrobots: {}", robots);
        // println("homes: {}", shelters);
        // i64 steps = search_p2(grid, robots, shelters_for_each);
        i64 steps = search_p2(grid, robots);
        if (steps == -1) {
            println("\tsearch from {} to \'{}\' failed", robots, END_SYMBOL);
            return "error";
        } else {
            step_sum += steps;
        }
        step_product *= step_sum;
        gcount++;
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
