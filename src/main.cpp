#include "main.h"

#include <algorithm>
#include <charconv>
#include <fstream>

#include "input_files.h"
#include <iostream>
#include <map>
#include <ranges>
#include <vector>

using namespace std;

const string DAY_01_PART_1_ANSWER ="273992372";
const string DAY_01_PART_2_ANSWER ="100606968";

optional<int64_t> parse_int64(string_view s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r')) s.remove_suffix(1);
    if (s.empty()) return std::nullopt;

    std::int64_t value{};
    const char* first = s.data();
    const char* last  = s.data() + s.size();

    auto [ptr, ec] = std::from_chars(first, last, value);
    if (ec != std::errc{} || ptr != last) return std::nullopt;  // bad input, overflow, or trailing junk
    return value;
}




constexpr auto  NUM_OF_COUNTS = 3;

string day01_part_1(string filename) {

    // cout << "\nreading from " << filename << endl;
    ifstream in_file(filename);

    // vector<int64_t> inputs;
    // for (string line; std::getline(in_file, line);) {
    //     int64_t n = std::stoll(line);
    //     inputs.push_back(n);
    //     cout << "read: " << n << endl;
    // }
    vector<int64_t> inputs = std::views::istream<std::int64_t>(in_file) | std::ranges::to<std::vector>();;

    map<int64_t,int64_t> tally_map;
    for (int64_t n: inputs) {
        tally_map[n]++;
    }

    vector<int64_t> counts;
    for (auto kv: tally_map) {
        int64_t v = kv.first;
        int64_t c = kv.second;
        counts.push_back(c);

    }
    auto begin = counts.begin();
    auto end = counts.end();





   std::ranges::partial_sort(begin, begin + NUM_OF_COUNTS,end, greater<int64_t>());




    // there are definitely very many very much better ways of doing this

    int64_t c1 = counts[0];
    int64_t c2 = counts[1];
    int64_t c3 = counts[2];

    int64_t answer = 1;
    int64_t found=0;
    for (auto kv: tally_map) {
        int64_t v = kv.first;
        int64_t c = kv.second;
        if ((c == c1) || (c == c2) || (c == c3)) {
            answer *= v;
            found++;
            if (found == 3) {break;}
        }
    }




    return  std::to_string(answer);
}

string day01_part_2(string filename) {

    // cout << "\nreading from " << filename << endl;
    ifstream in_file(filename);

    // vector<int64_t> inputs;
    // for (string line; std::getline(in_file, line);) {
    //     int64_t n = std::stoll(line);
    //     inputs.push_back(n);
    //     cout << "read: " << n << endl;
    // }
    vector<int64_t> inputs = std::views::istream<std::int64_t>(in_file) | std::ranges::to<std::vector>();;

    map<int64_t,int64_t> tally_map;
    for (int64_t n: inputs) {
        tally_map[n]++;
    }

    vector<int64_t> counts;
    for (auto kv: tally_map) {
        int64_t v = kv.first;
        int64_t c = kv.second;
        counts.push_back(c);

    }
    auto begin = counts.begin();
    auto end = counts.end();





    std::ranges::partial_sort(begin, begin + NUM_OF_COUNTS,end);




    // there are definitely very many very much better ways of doing this

    int64_t c1 = counts[0];
    int64_t c2 = counts[1];
    int64_t c3 = counts[2];

    int64_t answer = 1;
    int64_t found=0;
    for (auto kv: tally_map) {
        int64_t v = kv.first;
        int64_t c = kv.second;
        if ((c == c1) || (c == c2) || (c == c3)) {
            answer *= v;
            found++;
            if (found == 3) {break;}
        }
    }




    return  std::to_string(answer);
}






int main() {
    std::string filename = day_01_input_file;

    cout <<"Advent of Code, Day 01" << endl;
    cout <<"    ---------------------------------------------" << endl;
    cout <<"\t part 1: ";

    string answer_part_1 = day01_part_1(filename);
    cout <<"\t " << answer_part_1 << endl;

    if (answer_part_1 != DAY_01_PART_1_ANSWER) {

        cout << "\n\t\tDay 1, Part 1, answer is WRONG. Expected: \"" << DAY_01_PART_1_ANSWER
            <<"\", Received \""<< answer_part_1 << "\"" << endl << endl;

    }

    cout << "\t part 2: ";

    string answer_part_2 = day01_part_2(filename);
    cout <<"\t " << answer_part_2 << endl;

    if (answer_part_2 != DAY_01_PART_2_ANSWER) {

        cout << "\n\t\tDay 1, Part 2, answer is WRONG. Expected: \"" << DAY_01_PART_2_ANSWER
          <<"\", Received \""<< answer_part_2 << "\"" << endl << endl;

    }



   cout <<"    ---------------------------------------------\n";

    return 0;

}

