#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <set>
#include <stack>
#include <unordered_map>

#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_07_PART_1_ANSWER = "17147,16737";
constexpr string_view DAY_07_PART_2_ANSWER = "17124,14708";
constexpr string PART_1_GOAL = "SHOVEL";
constexpr string PART_2_GOAL = "X";
// constexpr double EPS = 1e-9;
constexpr double EPS = 0.0f;
#define TEST
namespace {
    struct Point {
        int64_t x{};
        int64_t y{};
        Point(string_view str) {
            vector<string_view> coords = split(str, ',');
            int64_t x_in = parse_int64(coords[0]).value();
            int64_t y_in = parse_int64(coords[1]).value();
            x = x_in;
            y = y_in;
        }
        Point() : x(-1), y(-1) {
        }
        Point(int64_t xx, int64_t yy) : x(xx), y(yy) {
        }
        Point mid_point(const Point &other) const {
            int64_t m_x = (x + other.x) / 2;
            int64_t m_y = (y + other.y) / 2;
            return {m_x, m_y};
        }
        constexpr bool operator==(const Point &) const = default;
        constexpr Point operator+(const Point &other) const {
            return {x + other.x, y + other.y};
        }
        constexpr Point operator-(const Point &other) const {
            return {x - other.x, y - other.y};
        }
    };
    struct Foint {
        double x{};
        double y{};
        Foint() : x(-1.0), y(-1.0) {
        }
        Foint(double xx, double yy) : x(xx), y(yy) {
        }
        Foint(const Point &p) {
            x = static_cast<double>(p.x);
            y = static_cast<double>(p.y);
        }
        constexpr bool operator==(const Foint &other) const {
            return
                    abs(x - other.x) <= EPS && abs(y - other.y) <= EPS;
        }
        constexpr Foint operator+(const Foint &other) const {
            return {x + other.x, y + other.y};
        }
        constexpr Foint operator-(const Foint &other) const {
            return {x - other.x, y - other.y};
        }
    };
}
template<>
struct std::formatter<Point> : std::formatter<std::string> {
    static auto format(const Point &p, std::format_context &ctx) {
        return std::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};
template<>
struct std::formatter<Foint> : std::formatter<std::string> {
    static auto format(const Foint &p, std::format_context &ctx) {
        return std::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};
Point find_goal(string goal, map<string, Point> locations,
                map<string, pair<string, Point> > offsets,
                map<string, pair<string, string> > mid_points) {
    stack<string> goals;
    goals.emplace(goal);
    while (!goals.empty()) {
        const string &top = goals.top();
        // print("goal: {}", top);
        // println("\t\t {}", goals);
        if (locations.contains(top)) {
            // println("\t know location for {}", top);
            goals.pop();
            continue;
        }
        if (offsets.contains(top)) {
            auto [offset_point, distance] = offsets[top];
            // println("\t know offset for {} is {} from {}", top, distance, offset_point);
            if (locations.contains(offset_point)) {
                goals.pop();
                // println("\t\t know location for {} which offsets {} by {}",offset_point,top, distance );
                Point offset_location = locations[offset_point];
                Point top_location = offset_location + distance;
                // println("\t\t{} ({}) + offset ({}) yields {} @ {}", offset_point, offset_location, distance,top, top_location);
                locations[top] = top_location;
                continue;
            } else {
                // println("\t\t location for {} unknown", offset_point);
                goals.push(offset_point);
                continue;
            }
        }
        if (mid_points.contains(top)) {
            auto [A, B] = mid_points[top];
            // println("\t{} is at mid point between {} and {}", top, A, B);
            bool a_good = locations.contains(A);
            bool b_good = locations.contains(B);
            if (a_good && b_good) {
                Point pA = locations[A];
                Point pB = locations[B];
                // println("\t\t location {} ({}) and location {} ({}) known",A,pA, B, pB );
                Point mP = pA.mid_point(pB);
                // println("\t\tmidpoint location for {} is {}", top, mP);
                locations[top] = mP;
                goals.pop();
                continue;
            }
            if (!a_good) {
                // println("\t\t point {} unknown", A);
                goals.push(A);
            }
            if (!b_good) {
                // println("\t\t point {} unknown", B);
                goals.push(B);
            }
            continue;
        }
        // println("reach bottom of goal search loop without any new deductions, current goal: {}", top);
        // println("locations[{}] yields {}", top, (locations.contains(top)? "found":"not found" ) );
        // println("offsets[{}] yields {}", top, offsets.contains(top)?"found":"not found");
        for (auto [key,v_pair]: offsets) {
            string o = v_pair.first;
            if (top == o) {
                // println("\toffsets[{}] = ({},{})", key, v_pair.first, v_pair.second);
                // println("\t\t have offset that refers to {}. offsets[{}]={} ",key,o, v_pair.second);
            }
        }
        // println("mid_points[{}] yields {}", top, mid_points.contains(top)?"found":"not found");
        Point n;
        return n;
    }
    return locations[goal];
}
string day07_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;
    map<string, Point> locations;
    map<string, pair<string, Point> > offsets;
    map<string, pair<string, string> > mid_points;
    while (getline(in_file, input)) {
        vector<string_view> parts = split(input, ' ');
        if (parts[2] == "at") {
            locations[string(parts[0])] = Point(parts[3]);
        } else if (parts[2] == "between") {
            mid_points[string(parts[0])] = pair<string, string>(parts[3], parts[5]);
        } else {
            // println("offset \t {}", input);
            Point off = Point(parts[2]);
            string offset_label = string(parts[4]);
            string base_label = string(parts[0]);
            offsets[base_label] = pair<string, Point>(offset_label, off);
            // offsets[string(parts[0])] = pair<string, Point>(parts[4], Point(parts[2]));
        }
    }
    // println("locations: {}", locations.size());
    // println("offsets: {}", offsets.size());
    // println("mid_points: {}", mid_points.size());
    Point shovel = find_goal(PART_1_GOAL, locations, offsets, mid_points);
    return format("{},{}", shovel.x, shovel.y);
}
struct At {
    string_view z;
    Point point;
    bool operator==(const At &) const = default;
};
struct From {
    string_view z;
    Point offset;
    string_view s;
    bool operator==(const From &) const = default;
};
struct Between {
    string_view z;
    string_view a;
    string_view b;
    bool operator==(const Between &) const = default;
};
using Instruction = variant<At, From, Between>;
using Graph = map<string_view, set<Instruction> >;

struct Equation {
    map<string_view, double> terms;
    Foint rhs;
    void eliminate(string_view var, const Equation& other)
    {
        auto mine_it = terms.find(var);
        if (mine_it == terms.end()) {
            return;
        }

        if (this == &other) {
            throw std::logic_error("Cannot eliminate equation using itself");
        }

        const double mine = mine_it->second;
        const double other_coeff = other.terms.at(var);

        if (std::abs(other_coeff) <= EPS) {
            throw std::runtime_error("Invalid pivot coefficient");
        }

        const double factor = mine / other_coeff;

        for (const auto& [name, coeff] : other.terms) {
            terms[name] -= factor * coeff;
        }

        rhs.x -= factor * other.rhs.x;
        rhs.y -= factor * other.rhs.y;
        terms.erase(var);
        erase_if(terms, [](const auto& entry) {
            return std::abs(entry.second) <= EPS;
        });
    }


};


// Equation make_equation(const Instruction& ins)
// {
//     return std::visit([](const auto& i) -> Equation {
//         using T = std::decay_t<decltype(i)>;
//
//         if constexpr (std::is_same_v<T, At>) {
//             return {
//                 {{i.z, 1.0}},
//                 {
//                     static_cast<double>(i.point.x),
//                     static_cast<double>(i.point.y)
//                 }
//             };
//         }
//         else if constexpr (std::is_same_v<T, From>) {
//             return {
//                 {{i.z, 1.0}, {i.s, -1.0}},
//                 {
//                     static_cast<double>(i.point.x),
//                     static_cast<double>(i.point.y)
//                 }
//             };
//         }
//         else if constexpr (std::is_same_v<T, Between>) {
//             return {
//                 {{i.z, 2.0}, {i.a, -1.0}, {i.b, -1.0}},
//                 {0.0, 0.0}
//             };
//         }
//     }, ins);
// }


static Equation convertInstructionToEquation(const variant<At, From, Between> &instruction) {
    map<string_view, double> terms;
    Foint rhs;
    if (const auto* at = std::get_if<At>(&instruction)) {
        terms[at->z] += 1.0;
        rhs = Foint(at->point);
    } else if (const auto* from = std::get_if<From>(&instruction)) {
        terms[from->z] += 1.0;
        terms[from->s] -= 1.0;
        rhs = Foint(from->offset);
    } else if (const auto* between = std::get_if<Between>(&instruction)) {
        terms[between->z] += 2.0;
        terms[between->a] -= 1.0;
        terms[between->b] -= 1.0;
        rhs = Foint(0.0, 0.0);
    }

    // Remove zero coefficients.
    std::erase_if(terms, [](const auto& entry) {
        return entry.second == 0.0;
    });

    return Equation(terms, rhs);
}
int check_answer(vector<Instruction> instruct_list, unordered_map<string_view, Equation> solved) {
   int checked = 0, skipped = 0, bad = 0;
        for (const auto &ins : instruct_list) {
            const Equation eq = convertInstructionToEquation(ins);   // fresh, unreduced
            double sx = 0, sy = 0;
            bool known = true;
            for (const auto &[name, coeff] : eq.terms) {
                const auto p = solved.find(name);
                if (p == solved.end() || p->second.terms.size() != 1) {
                    known = false;                  // this point isn't pinned down
                    break;
                }
                const double scale = p->second.terms.at(name);
                sx += coeff * p->second.rhs.x / scale;
                sy += coeff * p->second.rhs.y / scale;
            }
            if (!known) {
                ++skipped;
                continue;
            }
            ++checked;
            if (std::abs(sx - eq.rhs.x) > 1e-6 || std::abs(sy - eq.rhs.y) > 1e-6) {
                ++bad;
            }
        }
        std::println("checked: {}, skipped: {}, bad: {}", checked, skipped, bad);
        return bad;



}
string day07_part_2(const string &filename) {
    ifstream in_file(filename);
    string read_input;
    multimap<string, Point> locations;
    multimap<string, pair<string, Point> > offsets;
    multimap<string, pair<string, string> > mid_points;
    vector<Instruction> instruct_list;

    vector<string> input_lines;
    while (getline(in_file, read_input)) {
        input_lines.push_back(read_input);
    }

    for (const auto input: input_lines)
    {
        vector<string_view> parts = split(input, ' ');
        if (parts[2] == "at") {
            locations.emplace(parts[0], Point(parts[3]));
        } else if (parts[2] == "between") {
            mid_points.emplace(parts[0], pair<string, string>(parts[3], parts[5]));
        } else {
            // println("offset \t {}", input);
            Point off = Point(parts[2]);
            string offset_label = string(parts[4]);
            string base_label = string(parts[0]);
            offsets.emplace(base_label, pair<string, Point>(offset_label, off));
        }

    }

    for (const auto &[z, point]: locations) {
        Instruction ins = At{z, point};
        //println("At(z:{}, point:{})", z, point);
        instruct_list.push_back(ins);
    }
    for (const auto &[key, pair]: offsets) {
        const auto &[s,p] = pair;
        Instruction ins = From{key, p, s};
        //println("z: {} From s:{} o:{}", key, s, p);
        instruct_list.push_back(ins);
    }
    for (const auto &[z, value]: mid_points) {
        const auto &[a,b] = value;
        Instruction ins = Between{z, a, b};
        //println("z: {} Between a:{} b:{}", z, a, b);
        instruct_list.push_back(ins);
    }
    println("instruction count: {}", instruct_list.size());

    for (const auto& ins : instruct_list) {
        const Equation eq = convertInstructionToEquation(ins);

        // for (const auto& [name, coeff] : eq.terms) {
        //     print("{}: {}  ", name, coeff);
        // }
        //
        // println("= ({}, {})", eq.rhs.x, eq.rhs.y);
    }



    unordered_map<string_view, Equation> solved;
    for (const auto &ins: instruct_list) {
        Equation eq = convertInstructionToEquation(ins);
        for (const auto &[pivot, known]: solved) {
            eq.eliminate(pivot, known);
        }
        if (eq.terms.empty()) {
            continue;
        }
        const auto pivot = eq.terms.begin()->first;
        //println("Pivot: {}", pivot);

        for (const auto& [name, coeff] : eq.terms) {
            //print("{}: {}  ", name, coeff);
        }

        //println("= ({}, {})", eq.rhs.x, eq.rhs.y);


        for (auto &[known_pivot, known]: solved) {
            known.eliminate(pivot, eq);
        }
        solved.insert_or_assign(pivot, std::move(eq));
    }



    const auto it = solved.find("X");

    if (it == solved.end()) {
        throw std::runtime_error("X missing from solved");
    }

    const auto& row = it->second;

    println("Final equation:");

    for (const auto& [name, coeff] : row.terms) {
        //println("  [{}] = {}", name, coeff);
    }

    println("RHS: ({}, {})", row.rhs.x, row.rhs.y);

    const auto scale_it = row.terms.find("X");





    if (scale_it == row.terms.end()) {
        throw std::runtime_error("X missing from equation terms");
    }




    const double scale = row.terms.at("X");

    const int64_t x = static_cast<int64_t>(
        std::round(row.rhs.x / scale));
        println("diff x ({}) to row.rhs.x/scale ({}) : {}", x,row.rhs.x / scale, static_cast<double>(x) - (row.rhs.x / scale) );


    const int64_t y = static_cast<int64_t>(
        std::round(row.rhs.y / scale));
    println("diff y ({}) to row.rhs.y/scale ({}) : {}", y,row.rhs.y / scale, static_cast<double>(y) - (row.rhs.y / scale) );
    println("{}", std::format("final : {},{}", x, y));


    //
    // const double scale = scale_it->second;
    //
    // // Calculate the coordinates.
    // const int64_t x = static_cast<int64_t>(
    //     std::round(row.rhs.x / scale));
    //
    // const int64_t y = static_cast<int64_t>(
    //     std::round(row.rhs.y / scale));
    //
    //
    return std::format("{},{}", x, y);


}
bool day07_part1_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_07_tests_p1) {
            string a = day07_part_1(filename);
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
bool day07_part2_test() {
    bool all_passed = true;
    {
        for (auto [filename, expected_result]: day_07_tests_p2) {
            string a = day07_part_2(filename);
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
void day07() {
    cout << "Advent of Code, Day 07" << endl << endl;
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;
#ifdef TEST
    // day07_part1_test();
#else
    // cout.width(ANSWER_FIELD_WIDTH);
    // cout << std::right << "part 1: ";
    // string filename_p1 = day_07_input_p1_file;
    // string answer_part_1;
    // {
    //     auto start = chrono::steady_clock::now();
    //     answer_part_1 = day07_part_1(filename_p1);
    //     auto end = chrono::steady_clock::now();
    //     cout.width(ANSWER_FIELD_WIDTH);
    //     cout << std::right << answer_part_1;
    //     print_execution_time(start, end);
    // }
    // if (answer_part_1 != DAY_07_PART_1_ANSWER) {
    //     cout << "\n\t\tDay 7, Part 1, answer is WRONG. Expected: \"" << DAY_07_PART_1_ANSWER
    //             << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    // }
#endif
#ifdef TEST
    day07_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_07_input_p2_file;
    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day07_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        print_execution_time(start, end);
    }
    if (answer_part_2 != DAY_07_PART_2_ANSWER) {
        cout << "\n\t\tDay 7, Part 2, answer is WRONG. Expected: \"" << DAY_07_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
