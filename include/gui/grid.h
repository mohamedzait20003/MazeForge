#pragma once
#include "cell.h"
#include <vector>

class Grid {
public:
    Grid() = default;
    Grid(int rows, int cols);

    void reset(int rows, int cols);

    Cell& at(int row, int col);
    const Cell& at(int row, int col) const;

    void removeWall(int r1, int c1, int r2, int c2);

    std::vector<std::pair<int,int>> neighbors(int r, int c) const;

    bool inBounds(int r, int c) const;
    int rows() const { return rows_; }
    int cols() const { return cols_; }

private:
    int rows_ = 0;
    int cols_ = 0;
    std::vector<std::vector<Cell>> cells_;
};
