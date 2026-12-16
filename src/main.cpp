

#include "days.h"
#include "util.h"
// #define TIME_ALL

int main() {

    #ifdef TIME_ALL
    auto start = chrono::steady_clock::now();
    day01();
    day02();
    day03();
    day04();
    day05();
    day06();
    day07();
    day08();
    day11();
#endif
    day07();

// #ifdef TIME_ALL
     // day09();
     // day10();
     // day12();
// #endif

#ifdef TIME_ALL

        auto end = chrono::steady_clock::now();
    print_execution_time(start,end,true);

#endif


    return 0;

}
