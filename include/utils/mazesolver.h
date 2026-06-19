#pragma once

#include <QObject>
#include <utility>

#include "gui/grid.h"
#include "utils/mazegenerator.h"

class MazeSolver : public QObject {
    Q_OBJECT
public:
    explicit MazeSolver(QObject* parent = nullptr);
    virtual ~MazeSolver() = default;

    virtual void initialize(Grid& grid, std::pair<int,int> start, std::pair<int,int> end) = 0;

    bool step(Grid& grid);
    bool isDone() const;
    void reset();

signals:
    void solved(bool found);

protected:
    std::vector<StepRecord> steps_;
    int currentStep_ = 0;
    bool solveDone_  = false;
};
