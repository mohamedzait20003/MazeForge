#pragma once

#include <vector>
#include <QObject>
#include <optional>

#include "gui/cell.h"
#include "gui/grid.h"

struct StepRecord {
    std::vector<std::pair<std::pair<int,int>, Cell::State>> stateChanges;
    std::optional<std::pair<std::pair<int,int>, std::pair<int,int>>> wallRemoval;
};

class MazeGenerator : public QObject {
    Q_OBJECT
public:
    explicit MazeGenerator(QObject* parent = nullptr);
    virtual ~MazeGenerator() = default;

    virtual void initialize(Grid& grid) = 0;

    bool step(Grid& grid);
    bool isDone() const;
    void reset();

protected:
    std::vector<StepRecord> steps_;
    int currentStep_ = 0;
};
