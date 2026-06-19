#include <vector>
#include <random>
#include <algorithm>

#include "algorithms/prismalgorithm.h"

PrimsAlgorithm::PrimsAlgorithm(QObject* parent) : MazeGenerator(parent) {}

void PrimsAlgorithm::initialize(Grid& grid) {
    steps_.clear();
    currentStep_ = 0;

    int rows = grid.rows(), cols = grid.cols();
    std::vector<std::vector<bool>> inMaze(rows, std::vector<bool>(cols, false));
    std::vector<std::vector<bool>> inFrontier(rows, std::vector<bool>(cols, false));

    std::mt19937 rng(std::random_device{}());

    std::vector<std::pair<int,int>> frontier;

    auto addFrontier = [&](int r, int c) {
        for (auto [nr, nc] : grid.neighbors(r, c)) {
            if (!inMaze[nr][nc] && !inFrontier[nr][nc]) {
                inFrontier[nr][nc] = true;
                frontier.push_back({nr, nc});
                steps_.push_back({ {{{nr,nc}, Cell::State::Frontier}}, std::nullopt });
            }
        }
    };

    inMaze[0][0] = true;
    steps_.push_back({ {{{0,0}, Cell::State::Visited}}, std::nullopt });
    addFrontier(0, 0);

    while (!frontier.empty()) {
        int idx = std::uniform_int_distribution<int>(0, (int)frontier.size() - 1)(rng);
        auto [r, c] = frontier[idx];
        frontier.erase(frontier.begin() + idx);

        auto nbrs = grid.neighbors(r, c);
        std::shuffle(nbrs.begin(), nbrs.end(), rng);
        for (auto [nr, nc] : nbrs) {
            if (inMaze[nr][nc]) {
                inMaze[r][c] = true;

                steps_.push_back({
                    { {{r,c}, Cell::State::Visited} },
                    std::make_optional(std::make_pair(std::make_pair(nr,nc), std::make_pair(r,c)))
                });
                
                addFrontier(r, c);
                break;
            }
        }
    }
}
