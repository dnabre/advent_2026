#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <set>
#include "days.h"
#include "util.h"
#include "input_files.h"
constexpr string_view DAY_07_PART_1_ANSWER = "1347";
constexpr string_view DAY_07_PART_2_ANSWER = "33,41";
#define TEST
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
string day07_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;
    map<string, Point> locations;
    map<string, pair<string, Point> > offsets;
    map<string, pair<string, string> > mid_points;
    size_t line_count=0;
    while (getline(in_file, input)) {
        line_count++;
        print("{}", input);
        vector<string_view> parts = split(input, ' ');
        print("\t->\t");
        Point pp;
        if (parts[2] == "at") {
            //A is at 10606,13707
            println("location: {}", input);
            print("\t\tpoint: {}", parts[3]);
            pp = Point(parts[3]);
            println("\t {}", pp);
            println("location: |{}| is at {}", parts[0], pp);
            locations[string(parts[0])] = pp;
            // locations.insert(pair<string,Point>(parts[0],pp));
        } else if (parts[2] == "between") {
            //D is between E and B
            println("between-points: {}", input);
            println("\t\tpoint: n/a ");
            println("mid_point  |{}| -> mid point |{}| and |{}|", parts[0], parts[3], parts[5]);
            // mid_point.insert(pair<string,Point>(parts[0],pp));
            mid_points[string(parts[0])] = pair<string, string>(parts[3], parts[5]);
        } else {
            //C is -91,+60 from D
            println("offset-line {}", input);
            print("\t\tpoint: {}", parts[2]);
            pp = Point(parts[2]);
            println("\t {}", pp);
            println("offset |{}| from |{}| {}", parts[0], parts[4], pp);
            offsets[string(parts[0])] = pair<string, Point>(parts[4], pp);
        }
        println("read {} lines", line_count);
        println("\n\n");
        println("locations: ");
        for (const auto& [name, point] : locations)
            std::println("\t{}: {}", name, point);

        println("offsets:");
        for (const auto& [name, offset] : offsets)
            std::println("\t{}: ({}, {})", name, offset.first, offset.second);

        println("mid_points:");
        for (const auto& [name, mid] : mid_points)
            std::println("\t{}: ({}, {})", name, mid.first, mid.second);
    }
    string answer = "empty";
    return answer;
}
string day07_part_2(const string &filename) {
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
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_07_input_p1_file;
    string answer_part_1; {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day07_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        cout.width(ANSWER_FIELD_WIDTH * 2);
        cout << std::right << "Execution time: ";
        println("{} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_07_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_07_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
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
