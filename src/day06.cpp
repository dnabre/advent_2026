#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <set>
#include "days.h"
#include "util.h"
#include "input_files.h"


constexpr string_view DAY_06_PART_1_ANSWER = "1347";
constexpr string_view DAY_06_PART_2_ANSWER = "33,41";

// #define TEST


using label = int32_t;

class Point {
public:
    int32_t row;
    int32_t col;



    Point() : row(-1), col(-1) {
    }

    Point(int32_t r, int32_t c) : row(r), col(c) {
    }
};


template<>
struct std::formatter<Point> : std::formatter<std::string> {
    static auto format(const Point &p, std::format_context &ctx) {
        return std::format_to(ctx.out(), "({}, {})", p.row, p.col);
    }
};




Point orient(Point p, uint8_t variant) {
    int32_t row = p.row;
    int32_t col = p.col;
    bool swap_axes = (variant & 1) != 0;
    bool flip_first = (variant & 2) != 0;
    bool flip_second = (variant & 4) != 0;

    int32_t first = swap_axes ? col : row;
    int32_t second = swap_axes ? row : col;
    first = flip_first ? -first : first;
    second = flip_second ? -second : second;


    return Point(first, second);
}


string day06_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;

    map<label, set<label> > g;
    vector<string> inputs = views::istream<string>(in_file) | ranges::to<vector>();


    set<pair<label, label> > edges;
    set<label> nodes;


    for (const string& ln: inputs) {
        auto dash = ln.find('-');
        string node_name = ln.substr(0, dash);
        label node_label = stoll(node_name);
        nodes.insert(node_label);

        string rest = ln.substr(dash + 1);
        vector<string> parts = split(rest, ',');
        for (string p: parts) {
            label n = stoll(p);
            nodes.insert(n);
        }
    }


    for (string ln: inputs) {
        size_t dash = ln.find('-');
        string node_name = ln.substr(0, dash);
        label node_label = stoll(node_name);


        string rest = ln.substr(dash + 1);
        vector<string> parts = split(rest, ',');
        set<label> adj;
        for (string p: parts) {
            label n = stoll(p);

            g[node_label].insert(n);

            g[n].insert(node_label);
            pair<label, label> e1(n, node_label);
            pair<label, label> e2(node_label, n);
            edges.insert(e1);
            edges.insert(e2);
        }
    }


    set<label> left(nodes);
    size_t layers = 0;
    while (left.size() > 1) {
        layers++;
        vector<label> corners;
        vector<label> borders;
        for (label n: left) {
            if (g[n].size() == 2) {
                corners.push_back(n);
            }
            if (g[n].size() == 3) {
                borders.push_back(n);
            }
        }

        for (label n: corners) {
            for (label l: left) {
                g[l].erase(n);
            }
            g.erase(n);
            left.erase(n);
        }
        for (label n: borders) {
            for (label l: left) {
                g[l].erase(n);
            }
            g.erase(n);
            left.erase(n);
        }
    }
    label center;
    for (label c: left) {
        center = c;
    }

    label answer = center;
    return to_string(answer);
}

void set_point(label node, label y, label x, set<label> &placed,
               map<label, Point> &coords, vector<vector<label> > &grid, map<label, vector<label> > &g) {
    println("placing {} at ({}x{})    (adj list: {})", node, y, x, g[node]);

    placed.insert(node);
    coords.insert_or_assign(node, Point(y, x));
    grid[y][x] = node;
}

string day06_part_2(const string &filename) {
    ifstream in_file(filename);
    string input;

    map<label, vector<label> > g;
    vector<string> inputs = views::istream<string>(in_file) | ranges::to<vector>();


    set<pair<label, label> > edges;
    set<label> nodes;


    for (string ln: inputs) {
        auto dash = ln.find('-');
        string node_name = ln.substr(0, dash);
        label node_label = stoll(node_name);
        nodes.insert(node_label);

        string rest = ln.substr(dash + 1);
        vector<string> parts = split(rest, ',');
        for (string p: parts) {
            label n = stoll(p);
            nodes.insert(n);
        }
    }

    for (label n: nodes) {
        g[n] = vector<label>();
    }


    for (string ln: inputs) {
        size_t dash = ln.find('-');
        string node_name = ln.substr(0, dash);
        label node_label = stoll(node_name);


        string rest = ln.substr(dash + 1);
        vector<string> parts = split(rest, ',');
        set<label> adj;
        for (string p: parts) {
            label n = stoll(p);
            // g[node_label].insert(n);
            g[node_label].push_back(n);
            // g[n].insert(node_label);
            g[n].push_back(node_label);
            pair<label, label> e1(n, node_label);
            pair<label, label> e2(node_label, n);
            edges.insert(e1);
            edges.insert(e2);
        }
    }
    println("nodes: {}, {}", nodes.size(), 41 * 41);




    size_t height = sqrt(nodes.size());
    size_t width = sqrt(nodes.size());

    vector<vector<label> > grid(height, vector<label>(width, 0));

    map<label, Point> graph;

    set<label> placed;

    vector<label> corners;
    set<label> borders;
    for (label n: nodes) {
        if (g[n].size() == 2) {
            corners.push_back(n);
        }
        if (g[n].size() == 3) {
            borders.insert(n);
        }
    }
    label upper_left = corners.back();
    println("corners: {}", corners);
    set_point(upper_left, 0, 0, placed, graph, grid, g);
    set_point(g[upper_left][1], 1, 0, placed, graph, grid, g);
    set_point(g[upper_left][0], 0, 1, placed, graph, grid, g);


    println("----------------------");
    for (size_t x = 2; x < width - 1; x++) {
        // println("placed {}", placed);
        if (grid[0][x] != 0) {
            // println(" grid spot has already been filled (node {})", grid[0][x]);
            continue;
        }
        label to_my_left = grid[0][x - 1];

        // println("space to my left (0,{}) is {}, with adj: {}", x - 1, to_my_left, g[to_my_left]);
        for (label n: g[to_my_left]) {
            // println("\t looking at {}", n);
            if (placed.contains(n)) {
                // println("\t\t already placed {}", n);
                continue;
            }
            if (!borders.contains(n)) {
                // println("\t\t not a border piece {}", n);
                continue;
            }
            // go through adj list of node to left
            // println("\t\tconsidering {}, node to left {}, has adj: {}",n, to_my_left, g[to_my_left]);
            // println("\t\t\t {}  adj: {}",n, g[n]);

            set_point(n, 0, x, placed, graph, grid, g);

            break;
        }
    }


    println("----------------------");
    for (size_t y = 2; y < height - 1; y++) {
        // println("placed {}", placed);
        if (grid[y][0] != 0) {
            // println(" grid spot has already been filled (node {})", grid[0][x]);
            continue;
        }
        label above_me = grid[y - 1][0];

        // println("space to my left (0,{}) is {}, with adj: {}", x - 1, to_my_left, g[to_my_left]);
        for (label n: g[above_me]) {
            // println("\t looking at {}", n);
            if (placed.contains(n)) {
                // println("\t\t already placed {}", n);
                continue;
            }
            if (!borders.contains(n)) {
                // println("\t\t not a border piece {}", n);
                continue;
            }
            // go through adj list of node to left
            // println("\t\tconsidering {}, node to left {}, has adj: {}",n, to_my_left, g[to_my_left]);
            // println("\t\t\t {}  adj: {}",n, g[n]);

            set_point(n, y, 0, placed, graph, grid, g);

            break;
        }
    }
    bool found = false;
    for (label cp: corners) {
        if (placed.contains(cp)) {
            continue;
        }
        for (label a: g[grid[height - 2][0]]) {
            if (cp == a) {
                found = true;
                set_point(cp, height - 1, 0, placed, graph, grid, g);
                break;
            }
        }
        if (found) {
            break;
        }
    }

    found = false;
    for (label cp: corners) {
        if (placed.contains(cp)) {
            continue;
        }
        for (label a: g[grid[0][width - 2]]) {
            if (cp == a) {
                found = true;
                set_point(cp, 0, width - 1, placed, graph, grid, g);
                break;
            }
        }
        if (found) {
            break;
        }
    }
    print_grid(grid);
    for (size_t x = 1; x < width; x++) {
        for (size_t y = 1; y < height; y++) {
            label up = grid[y - 1][x];
            label left = grid[y][x - 1];
            if ((up == 0) || (left == 0)) {
                println("information for placement is missing for loc ({}x{}) up: {}, left{}", y, x, up, left);
                return "error";
            }

            println("trying to fill ({}x{}, up: {}, left: {}", y, x, up, left);
            for (label u: g[up]) {
                bool found = false;
                for (label v: g[left]) {
                    if (u == v) {
                        if (placed.contains(v) || placed.contains(u)) {
                            println("inferred placement of {} at ({}x{}) but it has aleady been placed",
                                    u, y, x);
                            continue;
                        }
                        set_point(u, y, x, placed, graph, grid, g);
                        found = true;
                        break;
                    }
                }
                if (found) {
                    break;
                }
            }
        }
    }


    print_grid(grid);

    set<label> everything;
    for (size_t y = 0; y < height; y++) {
        for (size_t x = 0; x < width; x++) {
            everything.insert(grid[y][x]);
            if (grid[y][x] == 0) {
                println("location ({}x{}) is empty", y, x);
            }
        }
    }
    println("placed: {}", placed.size());
    println("everything: {}", everything.size());
    println("nodese: {}", nodes.size());
    println("-----");
    println("widthxheight: {} x {}", width, height);
    println("-----\n\n");
    const std::array<std::tuple<label, int32_t, int32_t>, 3> anchors = {
        {
            {1, 47, 30},
            {2, 29, 59},
            {3, 56, 35}
        }
    };
    println("\n --------------------------------\n");
    auto [target_id, target_row, target_col] = anchors[0];
    label last_row;
    label last_col;
    for (uint8_t variant = 0; variant < 8; variant++) {
        println("variant: {}", variant);
        Point p1 = orient(graph[target_id], variant);
        label row = p1.row;
        label col = p1.col;
        label d_row = target_row - row;
        label d_col = target_col - col;
        println("\t d_row: {}, d_col: {}", d_row, d_col);
        auto place = [&](label id) {
            Point p = orient(graph[id], variant);
            return Point{p.row + d_row, p.col + d_col};
        };
        bool pass_all = true;
        for (size_t a = 0; a < anchors.size(); a++) {
            auto [target_id, target_row, target_col] = anchors[a];
            Point a_o = place(target_id);
            println("\t\t a={}, a_o: {}, ({}x{})", a, a_o, target_row, target_col);
            pass_all = pass_all && (a_o.row == target_row && a_o.col == target_col);
            auto p_t = place(2026);
            last_row = p_t.row;
            last_col = p_t.col;
            println("p_t(2026): {}", p_t);
        }
        println("\t\t pass_all: {}", pass_all);
        if (pass_all) {
            return format("{},{}", last_row,last_col);
        }
    }


    label answer = 2;
    return to_string(answer);
}




bool day06_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_06_tests_p1) {
            string a = day06_part_1(filename);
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


bool day06_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_06_tests_p2) {
            string a = day06_part_2(filename);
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

void day06() {
    cout << "Advent of Code, Day 06" << endl << endl;

    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;

#ifdef TEST

    day06_part1_test();

#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_06_input_p1_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day06_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);

        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_06_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_06_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif

#ifdef TEST

    day06_part2_test();

#else

    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_06_input_p2_file;
    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day06_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start); // cout << "\t ";
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }

    if (answer_part_2 != DAY_06_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_06_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }

    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;

#endif
}
