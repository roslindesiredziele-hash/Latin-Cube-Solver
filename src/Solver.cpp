#include "Solver.h"

#include <limits>
#include <vector>
#include <utility>

bool Solver::isValid(const Cube& cube, int layer, int row, int col, int value) const
{
    const int n = cube.size();
    for (int i = 0; i < n; ++i)
        if ((i != col && cube.get(layer, row, i) == value) ||
            (i != row && cube.get(layer, i, col) == value) ||
            (i != layer && cube.get(i, row, col) == value)) return false;
    return true;
}

bool Solver::solve(Cube& cube)
{
    calls = 0;
    if (!cube.isValid(true)) return false;
    if (cube.isCompleteAndValid()) return true;
    return search(cube);
}

bool Solver::search(Cube& cube)
{
    ++calls;
    const int n = cube.size();
    int bestLayer = -1, bestRow = -1, bestCol = -1;
    int bestCount = std::numeric_limits<int>::max();
    std::vector<int> bestCandidates;

    // Minimum Remaining Values: branch on the empty cell with fewest legal values.
    for (int l = 0; l < n; ++l)
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c)
            {
                if (cube.get(l, r, c) != 0) continue;
                std::vector<int> candidates;
                for (int value = 1; value <= n; ++value)
                    if (isValid(cube, l, r, c, value)) candidates.push_back(value);
                if (candidates.empty()) return false;
                if (static_cast<int>(candidates.size()) < bestCount)
                {
                    bestCount = static_cast<int>(candidates.size());
                    bestLayer = l; bestRow = r; bestCol = c;
                    bestCandidates = std::move(candidates);
                    if (bestCount == 1) goto selected;
                }
            }
selected:
    if (bestLayer == -1) return cube.isCompleteAndValid();
    for (int value : bestCandidates)
    {
        cube.set(bestLayer, bestRow, bestCol, value);
        if (search(cube)) return true;
        cube.set(bestLayer, bestRow, bestCol, 0);
    }
    return false;
}
