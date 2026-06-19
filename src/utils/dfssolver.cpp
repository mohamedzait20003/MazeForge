#include <map>
#include <stack>

#include "utils/dfssolver.h"

DFSSolver::DFSSolver(QObject* parent) : MazeSolver(parent) {}

void DFSSolver::initialize(Grid& grid, std::pair<int,int> start, std::pair<int,int> end) {
    steps_.clear();
    currentStep_ = 0;
    solveDone_   = false;

    std::map<std::pair<int,int>, std::pair<int,int>> parent;
    std::stack<std::pair<int,int>> stack;

    stack.push(start);
    parent[start] = {-1,-1};

    bool found = false;

    while (!stack.empty() && !found) {
        auto [r, c] = stack.top(); stack.pop();

        steps_.push_back({ {{{r,c}, Cell::State::SolverExplored}}, std::nullopt });

        if (std::make_pair(r,c) == end) { found = true; break; }

        const Cell& cell = grid.at(r, c);
        auto tryNeighbor = [&](int nr, int nc, bool wallBlocked) {
            if (grid.inBounds(nr,nc) && !wallBlocked && !parent.count({nr,nc})) {
                parent[{nr,nc}] = {r,c};
                stack.push({nr,nc});
            }
        };

        tryNeighbor(r-1, c, cell.wallTop);
        tryNeighbor(r+1, c, cell.wallBottom);
        tryNeighbor(r, c-1, cell.wallLeft);
        tryNeighbor(r, c+1, cell.wallRight);
    }

    if (found) {
        solveDone_ = true;
        std::pair<int,int> cur = end;

        while (cur != start) {
            steps_.push_back({ {{{cur.first,cur.second}, Cell::State::OnPath}}, std::nullopt });
            cur = parent[cur];
        }
        
        steps_.push_back({ {{{start.first,start.second}, Cell::State::Start}}, std::nullopt });
    }
}
