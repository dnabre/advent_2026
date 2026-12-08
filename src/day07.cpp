#include <chrono>
#include <map>
#include <ostream>
#include <ranges>

#include <stack>

#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_07_PART_1_ANSWER = "17147,16737";
constexpr string_view DAY_07_PART_2_ANSWER = "33,41";
// #define TEST
namespace {
    struct Point {
        int64_t x{};
        int64_t y{};
        Point(string_view str) {
            vector<string_view> coords = split(str, ',');
            int64_t x_in, y_in;
            x_in = parse_int64(coords[0]).value();
            y_in = parse_int64(coords[1]).value();
            x = x_in;
            y = y_in;
        }
        Point() : x(-1), y(-1) {
        }
        Point(int64_t x_, int64_t y_) : x(x_), y(y_) {
        }

        Point mid_point(const Point &other) {
            int64_t m_x = (x + other.x) /2 ;
            int64_t m_y = (y + other.y) /2;
            return Point(m_x, m_y);

        }
        Point opposite() const {
            int64_t n_x = 0 - x;
            int64_t n_y = 0 - y;
            return Point(n_x, n_y);
        }

        constexpr bool operator==(const Point &) const = default;
        constexpr Point operator+(const Point &other) const {
            return {x + other.x, y + other.y};
        }
        constexpr Point operator-(const Point &other) const {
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
Point  find_goal(string goal, map<string, Point> locations,
    map<string, pair<string, Point>> offsets,
    map<string, pair<string, string>> mid_points) {

    stack<string> goals;
    goals.emplace(goal);

    while (!goals.empty()) {
        const string& top = goals.top();
        print("goal: {}", top);
        println("\t\t {}", goals);
        if (locations.contains(top)) {
            println("\t know location for {}", top);
            goals.pop();
            continue;
        }
        if (offsets.contains(top)) {
            auto [offset_point, distance] = offsets[top];
            println("\t know offset for {} is {} from {}", top, distance, offset_point);
            if ( locations.contains(offset_point)) {
                goals.pop();
                println("\t\t know location for {} which offsets {} by {}",offset_point,top, distance );
                Point offset_location = locations[offset_point];
                Point top_location = offset_location + distance;
                println("\t\t{} ({}) + offset ({}) yields {} @ {}", offset_point, offset_location, distance,top, top_location);
                locations[top] = top_location;
                continue;
            } else {
                println("\t\t location for {} unknown", offset_point);
                goals.push(offset_point);
                continue;
            }
        }
        if (mid_points.contains(top)) {
            auto [ A,  B] = mid_points[top];
            println("\t{} is at mid point between {} and {}", top, A, B);
            bool a_good = locations.contains(A);
            bool b_good = locations.contains(B);
            if (a_good && b_good) {
                Point pA = locations[A];
                Point pB = locations[B];
                println("\t\t location {} ({}) and location {} ({}) known",A,pA, B, pB );
                Point mP = pA.mid_point(pB);
                println("\t\tmidpoint location for {} is {}", top, mP);
                locations[top] = mP;
                goals.pop();
                continue;
            }
            if (!a_good) {
                println("\t\t point {} unknown", A);
                goals.push(A);
            }
            if (!b_good) {
                println("\t\t point {} unknown", B);
                goals.push(B);
            }
            continue;
        }
        println("reach bottom of goal search loop without any new deductions, current goal: {}", top);
        println("locations[{}] yields {}", top, (locations.contains(top)? "found":"not found" ) );
        println("offsets[{}] yields {}", top, offsets.contains(top)?"found":"not found");
        for ( auto [key,v_pair]: offsets ) {

            string o = v_pair.first;

            if (top == o) {
                println("\toffsets[{}] = ({},{})", key, v_pair.first, v_pair.second);
                println("\t\t have offset that refers to {}. offsets[{}]={} ",key,o, v_pair.second);
            }
        }


        println("mid_points[{}] yields {}", top, mid_points.contains(top)?"found":"not found");




        Point n;
        return n;
    }



    println();
    println();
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
            println("offset \t {}", input);
            Point off = Point(parts[2]);
            string offset_label = string(parts[4]);
            string base_label = string(parts[0]);

            offsets[base_label] = pair<string, Point>(offset_label,off);


            // offsets[string(parts[0])] = pair<string, Point>(parts[4], Point(parts[2]));
        }
    }
    println("locations: {}", locations.size());
    println("offsets: {}", offsets.size());
    println("mid_points: {}", mid_points.size());

    Point shovel = find_goal("SHOVEL",locations, offsets, mid_points);





    return format("{},{}", shovel.x, shovel.y);
}

string day07_part_2(const string &filename) {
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
            println("offset \t {}", input);
            Point off = Point(parts[2]);
            string offset_label = string(parts[4]);
            string base_label = string(parts[0]);

            offsets[base_label] = pair<string, Point>(offset_label,off);



            //
            // Point o_off = Point(-off.x, -off.y);
            // offsets[string(parts[4])] = pair<string, Point>(parts[0], o_off);
        }

    }
    println("locations: {}", locations.size());
    println("offsets: {}", offsets.size());
    println("mid_points: {}", mid_points.size());

    for (auto [key,v_pair]: offsets ) {
        auto [off_name, off_value] = v_pair;

        // off_name + off_value = key;
        // key  - off_value == off_name
        // off_name = key + (-off_value)
        Point op_off = off_value.opposite();
        offsets[off_name] = pair<string,Point>(key, op_off);
    }



    Point shovel = find_goal("SHOVEL",locations, offsets, mid_points);





    return format("{},{}", shovel.x, shovel.y);
}

string day07_part_2_(const string &filename) {
    ifstream in_file(filename);
    string input;
    string answer = "empty";
    return answer;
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
    day07_part1_test();
#else
    // cout.width(ANSWER_FIELD_WIDTH);
    // cout << std::right << "part 1: ";
    // string filename_p1 = day_07_input_p1_file;
    // string answer_part_1; {
    //     auto start = chrono::steady_clock::now();
    //     answer_part_1 = day07_part_1(filename_p1);
    //     auto end = chrono::steady_clock::now();
    //     auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
    //     cout.width(ANSWER_FIELD_WIDTH);
    //     cout << std::right << answer_part_1;
    //     cout.width(ANSWER_FIELD_WIDTH * 2);
    //     cout << std::right << "Execution time: ";
    //     println("{} μs", elapsed.count());
    // }
    // if (answer_part_1 != DAY_07_PART_1_ANSWER) {
    //     cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_07_PART_1_ANSWER
    //             << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    // }
#endif
#ifdef TEST
    day07_part2_test();
#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_07_input_p2_file;
    string answer_part_2; {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day07_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start); // cout << "\t ";
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_2 != DAY_07_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_07_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;
#endif
}
