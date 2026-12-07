

#ifndef ADVENT_2026_DAYS_H
#define ADVENT_2026_DAYS_H
#include <string>
#include <charconv>
#include <fstream>
#include <ostream>
#include <chrono>
#include <iostream>
#include <ostream>
#include <unordered_set>



using namespace std;

constexpr size_t ANSWER_FIELD_WIDTH = 16;
constexpr size_t BAR_FIELD_WIDTH = 94;

void day01();
void day02();
void day03();
void day04();
void day05();
void day06();

string day01_part_1(const string &);
string day01_part_2(const string &);

string day02_part_1(const string &);
string day02_part_2(const string &);

string day03_part_1(const string &);
string day03_part_2(const string &);
bool day03_part1_test();
bool day03_part2_test();

string day04_part_1(const string &);
string day04_part_2(const string &);
bool day04_part1_test();
bool day04_part2_test();


string day05_part_1(const string &);
string day05_part_2(const string &);
bool day05_part1_test();
bool day05_part2_test();


string day06_part_1(const string &);
string day06_part_2(const string &);
bool day06_part1_test();
bool day06_part2_test();


#endif //ADVENT_2026_DAYS_H
