# [Advent of Code 2026](https://adventofcode.com/2026)

### Language of the Year: C++

Specifically, I'll be targetting C++23. I won't be using modules. Most compilers have good support, but the rest of the toolchian is spotty, especially outside of CMake/Ninja or MSVC.

<div style="width:100%;">
<table style="width:100%;">
  <tr>
    <th>Problem</th>
    <th></th>
    <th>1</th>
    <th>2</th>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/1">Day 1:  Dusty Shed </a></td>
    <td>Counting and Sorting</td>
    <td>*<a href="https://github.com/dnabre/advent_2026/blob/master/src/day01.cpp"> </a></td>
    <td>*<a href="https://github.com/dnabre/advent_2026/blob/master/src/day01.cpp"> </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/2">Day 2: Fulminating Farmland</a></td>
    <td>String Count/Manipulation</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day02.cpp">*</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day02.cpp">* </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/3">Day 3: Foggy Forest</a></td>
    <td>Squares on Grids</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day03.cpp"> *</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day03.cpp">*</a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/4">Day 4: Perilous Pier </a></td>
    <td>Pattern Analysis</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day04.cpp">*</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day04.cpp"> </a>*</td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/5">Day 5: Rhythmic Factory</a></td>
    <td> Combinatorics</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day05.cpp">*</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day05.cpp">*</a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/6">Day 6: Obscured Airfield</a></td>
    <td>Graph Transformations</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day06.cpp"> *</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day06.cpp">  *</a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/7">Day 7: Lava Flows</a></td>
    <td> Logic Search </td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day07.cpp">*</a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day07.cpp"> </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/8">Day 8: Word Pass</a></td>
    <td>String manipulation map to huge number</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day08.cpp">* </a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day08.cpp">* </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/9">Day 9: Peaceful Parlor </a></td>
    <td>Pathing Find in Grid</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day09.cpp"> </a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day09.cpp"> </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/10">Day 10: Icy Expanse</a></td>
    <td>State Search</td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day10.cpp"> </a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day10.cpp"> </a></td>
  </tr>

  <tr>
    <td><a href="https://adventofcode.com/2026/day/11">Day 11: Sprawling Warehouse</a></td>
    <td>VM with tracing execution backwards</td>
    <td>*<a href="https://github.com/dnabre/advent_2026/blob/master/src/day11.cpp"> </a></td>
    <td><a href="https://github.com/dnabre/advent_2026/blob/master/src/day11.cpp">* </a></td>
  </tr>
  <tr>
    <td><a href="https://adventofcode.com/2026/day/12">Day 12: Unfathomable Workshop </a></td>
    <td> Shortest Path on Unmannably Large Recursive Map </td>
    <td> <a href="https://github.com/dnabre/advent_2026/blob/master/src/day12.cpp"> </a></td>
    <td> <a href="https://github.com/dnabre/advent_2026/blob/master/src/day12.cpp"> </a></td>
  </tr>


</table>
</div>




|         | Day by Day Notes                                                                                                                                                                                                                  |
|---------|:-------------------------------------------------------------------------------------------------------------------------|
| Day 1  |  Due too poor toolchain issues, I have tossed the plan to use modules  |
| Day 4       |  Solution is slow, Part 2 in particular is extremely slow (10+ sec). Fixed - but not as readable                                                                   |
| Day 5             |  Really happen with how Part 2 worked out here - tight and fast.                                                                                                                                                                  |
| Day 6                |  Hardiest so far this year. A lot due to the write-ups being vague what they want (skewed squere, centter of graph)                                                                                                                                                                                                                                 |
| Day 7 p2                   |  Need to find a way to do this without using something like Z3                                                                                                                                                                                                                                                                                                                                                  |
| Day 8                                   |  Sounds like there is a faster way of doing this                                                                                                                                                                                                                                                                                                                                                                                                                 |

---------------------------

I haven't touch C++ since my first year of grad school, many, many years ago. So it's not just a matter of being rusty, but the language itself has evolved a lot since then. Modern C++ is arguably a totally different language. I will be trying to use new feature, but it's been a rough year, and the time/energy for AoC is at an all time low.

 Beyond the normal AoC sloppiness, this code-base is not a good learning resource for C++ programming.

Toolchain:
  * clang version 23.1.6
  * Target: aarch64-w64-windows-gnu
  * Using msys/clangarm64/clang++
  * Clion IDE

Per [AoC Rules](https://adventofcode.com/2026/about), inputs are not shared.
