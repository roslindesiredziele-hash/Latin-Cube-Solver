# Latin Cube Solver

A C++17 implementation of a three-dimensional Latin cube generator and backtracking solver, developed as an algorithms coursework project.

## Problem

For a cube of order n, each value in 1..n must occur exactly once in every row, column and depth line. Zero represents an empty cell in a puzzle. A valid partial board must not already contain a duplicate among the three intersecting lines.

## Implementation

- Cyclic Latin-cube generation, symbol permutation and layer permutation.
- Cell masking with a shuffled list of cell indices, so masking has a finite O(n³) bound and cannot stall by repeatedly selecting already-empty cells.
- Pre-solve validation of all clues and post-solve validation of a complete board.
- Recursive backtracking with a Minimum Remaining Values (MRV) heuristic: select the empty cell with the fewest legal candidates first.
- Portable timing using std::chrono::steady_clock.
- Reproducible benchmark seeds and median, quartile and IQR output.

The solver returns false for invalid pre-filled boards and does not treat an arbitrary fully populated board as a successful solution.

## Build and test

Requirements: CMake 3.16+ and a C++17 compiler.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Run the benchmark from the repository root:

```bash
./build/latin_cube_benchmark
```

It writes sample cubes and benchmark measurements under data/. Benchmark inputs are regenerated using fixed per-run seeds.

## Tests

The test executable covers invalid cube size, generated complete Latin cubes, valid partial boards and successful solving, duplicate pre-filled clues and invalid completed boards, complete valid boards, full masking and invalid mask ratios.

## Complexity

For n³ cells, checking a candidate currently scans the corresponding row, column and depth line in O(n). MRV evaluates candidate sets for empty cells at each search node, adding selection overhead in exchange for reducing the branching factor in many cases. Backtracking remains exponential in the worst case; MRV does not change that worst-case classification.

## Project structure

```text
src/
  Cube.h / Cube.cpp
  Solver.h / Solver.cpp
  main.cpp
tests/
  latin_cube_tests.cpp
CMakeLists.txt
.github/workflows/ci.yml
data/
report/
```

## Scope

This is a coursework solver and benchmark, not a general-purpose constraint-programming library. Performance depends strongly on cube size, clue distribution and seed.
