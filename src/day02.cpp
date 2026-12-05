#include "days.h"


#include <fstream>
#include <chrono>
#include <iostream>
#include <set>

#include "input_files.h"




constexpr string_view DAY_02_PART_1_ANSWER = "3840";
constexpr string_view DAY_02_PART_2_ANSWER = "6493";


// #define TEST

constexpr string_view STATES = string_view{"roygbv"};

static size_t distance(const string &program) {

    size_t dist = 0;
    size_t state = 0;
    for (char ch: program) {
        bool found = false;
        size_t steps = 0;
        while (!found) {
            state = (state + 1) % STATES.length();
            steps++;
            if (ch == STATES[state]) { // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
                found = true;
                dist += steps;
            }
        }
    }
    return dist;
}

string day02_part_1(const string &filename)  {
    ifstream in_file(filename);
    string program;
    getline(in_file, program);
    return  to_string( distance(program));
}


string day02_part_2(const string& filename) {
    string program;
    ifstream in_file(filename);
    getline(in_file, program);
    multiset<char> bag(program.begin(), program.end());

    string result;
    size_t state =0;
    while (!bag.empty()) {
        if (char ss = STATES[state]; bag.contains(ss)) { // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
            result.push_back(ss);
            bag.erase(bag.find(ss));
        } else {
            while (!bag.contains(ss)) {
                state = (state + STATES.length() - 1) % STATES.length();
                ss = STATES[state]; // NOLINT(*-pro-bounds-avoid-unchecked-container-access)
            }
        }
    }
    return  to_string( distance(result));

}

void day02() {
    cout << "Advent of Code, Day 02" << '\n';
    cout << "    ---------------------------------------------" << '\n';
    #ifdef TEST


    {
        auto inputs = {day_02_test_p1_01_file, day_02_test_p1_02_file,day_02_test_p1_03_file,day_02_test_p1_04_file };
        auto targets = {16,11,30,35};

        for (auto [problem_file, goal] : views::zip(inputs,targets)) {
            string a = day02_part_1(problem_file);

            string line;
            ifstream in_file(problem_file);
            getline(in_file, line);

            println("{} -> {}   correct: {}",line, a, a == to_string(goal));
        }
    }
    cout << "    ---------------------------------------------\n";
    #else

    cout << "\t part 1: ";
    string filename_p1 = day_02_input_file;
    string answer_part_1;
    {

        auto start = chrono::steady_clock::now();
        answer_part_1 = day02_part_1(filename_p1);

        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_1 << "\t";
        println("Execution time: {} μs", elapsed.count());
    }
    if (answer_part_1 != DAY_02_PART_1_ANSWER) {
        cout << "\n\t\tDay 2, Part 1, answer is WRONG. Expected: \"" << DAY_02_PART_1_ANSWER
                << "\", Received \"" << answer_part_1 << "\"" << endl << endl;
    }
#endif



#ifdef TEST


    {
        auto inputs = {day_02_test_p2_01_file, day_02_test_p2_02_file, day_02_test_p2_03_file, day_02_test_p2_04_file};
        auto targets = {32, 33, 55, 103};

        for (auto [problem_file, goal]: views::zip(inputs, targets)) {
            string a = day02_part_2(problem_file);

            string line;
            ifstream in_file(problem_file);
            getline(in_file, line);

            println("{} -> {}   correct: {}", line, a, a == to_string(goal));

        }
    }
    cout << "    ---------------------------------------------\n";
#else


    cout << "\t part 2: ";
    string filename_p2 = day_02_input_file;
    string answer_part_2;
    {
        auto start = chrono::steady_clock::now();
        answer_part_2 = day02_part_2(filename_p2);
        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "\t " << answer_part_2 << "\t";
        println("Execution time: {} μs", elapsed.count());
    }

    if (answer_part_2 != DAY_02_PART_2_ANSWER) {
        cout << "\n\t\tDay 2, Part 2, answer is WRONG. Expected: \"" << DAY_02_PART_2_ANSWER
                << "\", Received \"" << answer_part_2 << "\"" << endl << endl;
    }
    cout << "    ---------------------------------------------\n";
#endif


}
