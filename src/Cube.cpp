#include "Cube.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

Cube::Cube(int size) : n(size)
{
    if (size <= 0) throw std::invalid_argument("Cube size must be greater than 0.");
    cube.assign(n, std::vector<std::vector<int>>(n, std::vector<int>(n, 0)));
}

int Cube::size() const { return n; }

int Cube::get(int layer, int row, int col) const
{
    if (layer < 0 || layer >= n || row < 0 || row >= n || col < 0 || col >= n)
        throw std::out_of_range("Cube index out of range.");
    return cube[layer][row][col];
}

void Cube::set(int layer, int row, int col, int value)
{
    if (layer < 0 || layer >= n || row < 0 || row >= n || col < 0 || col >= n)
        throw std::out_of_range("Cube index out of range.");
    if (value < 0 || value > n) throw std::invalid_argument("Cube value must be zero or in [1, n].");
    cube[layer][row][col] = value;
}

void Cube::generateLatinCube()
{
    for (int l = 0; l < n; ++l)
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c)
                cube[l][r][c] = (l + r + c) % n + 1;
}

void Cube::renameSymbols()
{
    std::vector<int> mapping(n);
    std::iota(mapping.begin(), mapping.end(), 1);
    for (int i = n - 1; i > 0; --i) std::swap(mapping[i], mapping[std::rand() % (i + 1)]);
    for (auto& layer : cube)
        for (auto& row : layer)
            for (int& value : row)
                if (value != 0) value = mapping[value - 1];
}

void Cube::permuteLayers()
{
    for (int i = n - 1; i > 0; --i) std::swap(cube[i], cube[std::rand() % (i + 1)]);
}

void Cube::maskCells(double ratio)
{
    if (ratio < 0.0 || ratio > 1.0) throw std::invalid_argument("Mask ratio must be between 0 and 1.");
    const std::size_t total = static_cast<std::size_t>(n) * n * n;
    const std::size_t count = static_cast<std::size_t>(total * ratio);
    std::vector<std::size_t> positions(total);
    std::iota(positions.begin(), positions.end(), 0);
    // A shuffled index list bounds work to O(n^3); no retry loop can stall.
    for (std::size_t i = total; i > 1; --i)
        std::swap(positions[i - 1], positions[static_cast<std::size_t>(std::rand()) % i]);
    for (std::size_t i = 0; i < count; ++i)
    {
        const std::size_t p = positions[i];
        const int layer = static_cast<int>(p / (static_cast<std::size_t>(n) * n));
        const int row = static_cast<int>((p / n) % n);
        const int col = static_cast<int>(p % n);
        cube[layer][row][col] = 0;
    }
}

bool Cube::isValid(bool allowEmpty) const
{
    for (int l = 0; l < n; ++l)
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c)
            {
                const int value = cube[l][r][c];
                if (value == 0) { if (!allowEmpty) return false; else continue; }
                if (value < 1 || value > n) return false;
                for (int k = 0; k < n; ++k)
                    if ((k != c && cube[l][r][k] == value) ||
                        (k != r && cube[l][k][c] == value) ||
                        (k != l && cube[k][r][c] == value)) return false;
            }
    return true;
}

bool Cube::isCompleteAndValid() const { return isValid(false); }

void Cube::print() const
{
    for (int l = 0; l < n; ++l)
    {
        std::cout << "Layer " << l << '\n';
        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c) std::cout << cube[l][r][c] << ' ';
            std::cout << '\n';
        }
        std::cout << '\n';
    }
}

bool Cube::saveCSV(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file) return false;
    for (int l = 0; l < n; ++l)
    {
        file << "Layer " << l << '\n';
        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c)
            {
                if (c) file << ',';
                file << cube[l][r][c];
            }
            file << '\n';
        }
        file << '\n';
    }
    return static_cast<bool>(file);
}
