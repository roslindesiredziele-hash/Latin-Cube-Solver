#ifndef SOLVER_H
#define SOLVER_H
#include "Cube.h"

class Solver
{
public:
    long long calls = 0;
    bool solve(Cube& cube);

private:
    bool isValid(const Cube& cube, int layer, int row, int col, int value) const;
    bool search(Cube& cube);
};

#endif
