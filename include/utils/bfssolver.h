#pragma once

#include "utils/mazesolver.h"

class BFSSolver : public MazeSolver {
    Q_OBJECT
public:
    explicit BFSSolver(QObject* parent = nullptr);

    void initialize(Grid& grid, std::pair<int,int> start, std::pair<int,int> end) override;
};
