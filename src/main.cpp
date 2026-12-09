

#include "days.h"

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
#endif
    day08();

    // day09();
    // day10();
    // day11();
    // day12();


#ifdef TIME_ALL

        auto end = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start); // cout << "\t ";
        cout << std::right << "Execution time: ";
        println("{} ms", elapsed.count());
#endif


    return 0;

}
