#include <vector>
#include <random>
#include <numeric>
#include <algorithm>

#include "algorithms/kruskalsalgorithm.h"

struct UnionFind {
    std::vector<int> parent, rank_;
    UnionFind(int n) : parent(n), rank_(n, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    
    bool unite(int a, int b) {
        a = find(a); b = find(b);

        if (a == b)
            return false;
        
        if (rank_[a] < rank_[b])
            std::swap(a, b);
        
        parent[b] = a;

        if (rank_[a] == rank_[b])
            ++rank_[a];
        
        return true;
    }
};

KruskalsAlgorithm::KruskalsAlgorithm(QObject* parent) : MazeGenerator(parent) {}

void KruskalsAlgorithm::initialize(Grid& grid) {
    steps_.clear();
    currentStep_ = 0;

    int rows = grid.rows(), cols = grid.cols();
    std::mt19937 rng(std::random_device{}());

    struct Edge { int r1,c1,r2,c2; };
    std::vector<Edge> edges;
    
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (r + 1 < rows)
                edges.push_back({r, c, r+1, c});
            
            if (c + 1 < cols)
                edges.push_back({r, c, r, c+1});
        }
    }

    std::shuffle(edges.begin(), edges.end(), rng);

    auto id = [&](int r, int c) {
        return r * cols + c;
    };

    UnionFind uf(rows * cols);

    {
        StepRecord init;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                init.stateChanges.push_back({{r,c}, Cell::State::Visited});
        steps_.push_back(std::move(init));
    }

    for (auto& e : edges) {
        if (uf.unite(id(e.r1,e.c1), id(e.r2,e.c2))) {
            steps_.push_back({
                { {{e.r1,e.c1}, Cell::State::InProgress},
                  {{e.r2,e.c2}, Cell::State::InProgress} },
                std::make_optional(std::make_pair(std::make_pair(e.r1,e.c1), std::make_pair(e.r2,e.c2)))
            });
            
            steps_.push_back({
                { {{e.r1,e.c1}, Cell::State::Visited},
                  {{e.r2,e.c2}, Cell::State::Visited} },
                std::nullopt
            });
        }
    }
}
