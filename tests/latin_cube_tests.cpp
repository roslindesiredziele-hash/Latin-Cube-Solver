#include "Cube.h"
#include "Solver.h"
#include <cassert>
#include <cstdlib>
#include <stdexcept>
int main() {
 bool threw=false; try { Cube bad(0); } catch(const std::invalid_argument&) { threw=true; } assert(threw);
 Cube valid(4); valid.generateLatinCube(); assert(valid.isCompleteAndValid());
 Cube puzzle(valid); puzzle.set(0,0,0,0); puzzle.set(2,1,3,0);
 assert(puzzle.isValid(true)); Solver solver; assert(solver.solve(puzzle)); assert(puzzle.isCompleteAndValid());
 Cube invalid(3); invalid.generateLatinCube(); invalid.set(0,0,0,invalid.get(0,0,1));
 assert(!invalid.isValid(true)); assert(!solver.solve(invalid));
 Cube complete(3); complete.generateLatinCube(); assert(solver.solve(complete)); assert(complete.isCompleteAndValid());
 Cube masked(3); masked.generateLatinCube(); std::srand(7); masked.maskCells(1.0);
 int zeros=0; for(int l=0;l<3;++l) for(int r=0;r<3;++r) for(int c=0;c<3;++c) if(masked.get(l,r,c)==0) ++zeros;
 assert(zeros==27 && masked.isValid(true));
 threw=false; try { masked.maskCells(1.1); } catch(const std::invalid_argument&) { threw=true; } assert(threw);
 return 0;
}
