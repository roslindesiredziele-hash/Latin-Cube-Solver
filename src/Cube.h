#ifndef CUBE_H
#define CUBE_H

#include <string>
#include <vector>

class Cube
{
private:
    int n;
    std::vector<std::vector<std::vector<int>>> cube;

public:
    explicit Cube(int size);
    int size() const;
    int get(int layer, int row, int col) const;
    void set(int layer, int row, int col, int value);
    void generateLatinCube();
    void renameSymbols();
    void permuteLayers();
    void maskCells(double ratio);
    void print() const;
    bool saveCSV(const std::string& filename) const;
    bool isValid(bool allowEmpty = true) const;
    bool isCompleteAndValid() const;
};

#endif
