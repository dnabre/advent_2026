
#include <chrono>
#include <map>
#include <ostream>
#include <ranges>
#include <set>


#include "days.h"
#include "util.h"
#include "input_files.h"


constexpr string_view DAY_06_PART_1_ANSWER = "1347";
constexpr string_view DAY_06_PART_2_ANSWER = "40020712";



// #define TEST


using label = uint32_t;



string day06_part_1(const string &filename) {
    ifstream in_file(filename);
    string input;

    map<label, set<label> > g;
    vector<string> inputs = views::istream<string>(in_file) | ranges::to<vector>();

    int lines =inputs.size();
    set<pair<label,label>> edges;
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
    println("found {} nodes", nodes.size());
    for (label n: nodes) {
        g[n] = set<label>();
    }


    for (string ln: inputs) {

        auto dash = ln.find('-');
        string node_name = ln.substr(0, dash);
        label node_label = stoll(node_name);


        string rest = ln.substr(dash + 1);
        vector<string> parts = split(rest, ',');
        set<label> adj;
        for (string p: parts) {
            label n = stoll(p);
            g[node_label].insert(n);
            g[n].insert(node_label);
            pair<label,label> e1(n,node_label);
            pair<label,label> e2(node_label, n);
            edges.insert(e1);
            edges.insert(e2);
        }
    }


    set<label> test_nodes;
    for (label l= 1 ; l <= nodes.size(); l++) {
        test_nodes.insert(l);
    }

    set<label> left(nodes);
    size_t layers =0;
    while (left.size() > 1)
    {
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



        println("\n\t left: {}",left.size());
        println("\t corners: {}", corners.size());
        println("\t borders: {}", borders.size());
    }
    println();
    println("layers: {}", layers);
    label center;
    for (label c: left) {
        center = c;
    }
    println("center: {}", center);





    cout << "    ---------------------------------------------\n";
    label answer = center;
    return to_string(answer);
}

string day06_part_2(const string &filename) {

    ifstream in_file(filename);
    string input;
    getline(in_file, input);

    label answer = 2;
    return to_string(answer);;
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


bool day06_part2_test() {  bool all_passed = true;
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
