#include <map>
#include <queue>

#include "utils/bfssolver.h"

BFSSolver::BFSSolver(QObject* parent) : MazeSolver(parent) {}

void BFSSolver::initialize(Grid& grid, std::pair<int,int> start, std::pair<int,int> end) {
    steps_.clear();
    currentStep_ = 0;
    solveDone_ = false;

    std::map<std::pair<int,int>, std::pair<int,int>> parent;
    std::queue<std::pair<int,int>> queue;

    queue.push(start);
    parent[start] = {-1,-1};

    bool found = false;

    while (!queue.empty() && !found) {
        auto [r, c] = queue.front(); queue.pop();

        steps_.push_back({ {{{r,c}, Cell::State::SolverExplored}}, std::nullopt });

        if (std::make_pair(r,c) == end) { found = true; break; }

        const Cell& cell = grid.at(r, c);
        auto tryNeighbor = [&](int nr, int nc, bool wallBlocked) {
            if (grid.inBounds(nr,nc) && !wallBlocked && !parent.count({nr,nc})) {
                parent[{nr,nc}] = {r,c};
                queue.push({nr,nc});
            }
        };

        tryNeighbor(r-1, c,   cell.wallTop);
        tryNeighbor(r+1, c,   cell.wallBottom);
        tryNeighbor(r,   c-1, cell.wallLeft);
        tryNeighbor(r,   c+1, cell.wallRight);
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
