#include "days.h"
#include "util.h"
#include <algorithm>

#include <fstream>

#include "input_files.h"
#include <iostream>
#include <map>
#include <ranges>
#include <vector>

#include "util.h"
using namespace std;

constexpr string DAY_01_PART_1_ANSWER ="273992372";
constexpr string DAY_01_PART_2_ANSWER ="100606968";






constexpr auto  NUM_OF_COUNTS = 3;

string day01_part_1(const string &filename) {

    ifstream in_file(filename);
    vector<int64_t> inputs = std::views::istream<std::int64_t>(in_file) | std::ranges::to<std::vector>();
    map<int64_t,int64_t> tally_map;
    for (int64_t n: inputs) {
        tally_map[n]++;
    }

    vector<int64_t> counts;
    for (int64_t val: tally_map | views::values) {
        // int64_t v = kv.first;
        int64_t c = val;
        counts.push_back(c);

    }
    auto begin = counts.begin();
    auto end = counts.end();





    std::ranges::partial_sort(begin, begin + NUM_OF_COUNTS, end, greater<>());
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
string day01_part_2(const string &filename){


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
    for (int64_t val: tally_map | views::values) {
        int64_t c = val;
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
    for (auto [v, c]: tally_map) {
        if ((c == c1) || (c == c2) || (c == c3)) {
            answer *= v;
            found++;
            if (found == 3) {break;}
        }
    }




    return  std::to_string(answer);
}






void day01_() {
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


}






void day01() {
    cout << "Advent of Code, Day 01" << endl << endl;

    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------";
    cout << endl;

#ifdef TEST

    day01_part1_test();

#else
    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 1: ";
    string filename_p1 = day_01_input_file;
    string answer_part_1;
    {
        auto start = chrono::steady_clock::now();
        answer_part_1 = day01_part_1(filename_p1);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_1;
        print_execution_time(start,end);
    }
    if (answer_part_1 != DAY_01_PART_1_ANSWER) {
        cout << "\n\t\tDay 1, Part 1, answer is WRONG. Expected: \"" << DAY_01_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif

#ifdef TEST

    day01_part2_test();

#else

    cout.width(ANSWER_FIELD_WIDTH);
    cout << std::right << "part 2: ";
    string filename_p2 = day_01_input_file;
    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day01_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        cout.width(ANSWER_FIELD_WIDTH);
        cout << std::right << answer_part_2;
        print_execution_time(start,end);
    }

    if (answer_part_2 != DAY_01_PART_2_ANSWER) {
        cout << "\n\t\tDay 1, Part 2, answer is WRONG. Expected: \"" << DAY_01_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }

    cout.width(BAR_FIELD_WIDTH);
    cout << std::right << "------------------------------------------------------------------------------------------"
            << endl;

#endif
}
