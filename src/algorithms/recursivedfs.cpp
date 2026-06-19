#include <stack>
#include <vector>
#include <random>
#include <algorithm>

#include "algorithms/recursivedfs.h"

RecursiveDFS::RecursiveDFS(QObject* parent) : MazeGenerator(parent) {}

void RecursiveDFS::initialize(Grid& grid) {
    steps_.clear();
    currentStep_ = 0;

    int rows = grid.rows(), cols = grid.cols();
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));

    std::mt19937 rng(std::random_device{}());

    std::stack<std::pair<int,int>> stack;
    stack.push({0, 0});
    visited[0][0] = true;

    steps_.push_back({ {{{0,0}, Cell::State::InProgress}}, std::nullopt });

    while (!stack.empty()) {
        auto [r, c] = stack.top();

        auto nbrs = grid.neighbors(r, c);
        std::shuffle(nbrs.begin(), nbrs.end(), rng);

        bool pushed = false;
        for (auto [nr, nc] : nbrs) {
            if (!visited[nr][nc]) {
                visited[nr][nc] = true;

                steps_.push_back({
                    { {{r,c},  Cell::State::Visited},
                      {{nr,nc}, Cell::State::InProgress} },
                    std::make_optional(std::make_pair(std::make_pair(r,c), std::make_pair(nr,nc)))
                });

                stack.push({nr, nc});
                pushed = true;
                break;
            }
        }

        if (!pushed) {
            steps_.push_back({ {{{r,c}, Cell::State::Visited}}, std::nullopt });
            stack.pop();
        }
    }
}
