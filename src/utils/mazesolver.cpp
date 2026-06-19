#include "utils/mazesolver.h"

MazeSolver::MazeSolver(QObject* parent) : QObject(parent) {}

bool MazeSolver::step(Grid& grid) {
    if (isDone()) return true;

    const StepRecord& rec = steps_[currentStep_++];

    for (auto& [pos, state] : rec.stateChanges)
        grid.at(pos.first, pos.second).state = state;

    if (rec.wallRemoval.has_value()) {
        auto [a, b] = rec.wallRemoval.value();
        grid.removeWall(a.first, a.second, b.first, b.second);
    }

    if (isDone())
        emit solved(solveDone_);

    return isDone();
}

bool MazeSolver::isDone() const {
    return currentStep_ >= static_cast<int>(steps_.size());
}

void MazeSolver::reset() {
    steps_.clear();
    currentStep_ = 0;
    solveDone_   = false;
}
