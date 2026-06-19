#include "gui/grid.h"

Grid::Grid(int rows, int cols) {
    reset(rows, cols);
}

void Grid::reset(int rows, int cols) {
    rows_ = rows;
    cols_ = cols;
    cells_.assign(rows, std::vector<Cell>(cols));

    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            cells_[r][c].row = r;
            cells_[r][c].col = c;
        }
    }
}

Cell& Grid::at(int row, int col) {
    return cells_[row][col];
}

const Cell& Grid::at(int row, int col) const {
    return cells_[row][col];
}

void Grid::removeWall(int r1, int c1, int r2, int c2) {
    int dr = r2 - r1;
    int dc = c2 - c1;

    if (dr == -1) {
        cells_[r1][c1].wallTop = false;
        cells_[r2][c2].wallBottom = false;
    }

    if (dr ==  1) {
        cells_[r1][c1].wallBottom = false;
        cells_[r2][c2].wallTop = false;
    }

    if (dc == -1) {
        cells_[r1][c1].wallLeft = false;
        cells_[r2][c2].wallRight = false;
    }

    if (dc ==  1) {
        cells_[r1][c1].wallRight = false;
        cells_[r2][c2].wallLeft = false;
    }
}

std::vector<std::pair<int,int>> Grid::neighbors(int r, int c) const {
    std::vector<std::pair<int,int>> result;

    for (auto [dr, dc] : std::initializer_list<std::pair<int,int>>{{-1,0},{1,0},{0,-1},{0,1}})
        if (inBounds(r + dr, c + dc))
            result.push_back({r + dr, c + dc});
    return result;
}

bool Grid::inBounds(int r, int c) const {
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}
