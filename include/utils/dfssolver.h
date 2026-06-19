#pragma once
#include "utils/mazesolver.h"

class DFSSolver : public MazeSolver {
    Q_OBJECT
public:
    explicit DFSSolver(QObject* parent = nullptr);
    void initialize(Grid& grid,
                    std::pair<int,int> start,
                    std::pair<int,int> end) override;
};
