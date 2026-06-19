#include "utils/mazegenerator.h"

MazeGenerator::MazeGenerator(QObject* parent) : QObject(parent) {}

bool MazeGenerator::step(Grid& grid) {
    if (isDone()) return true;

    const StepRecord& rec = steps_[currentStep_++];

    for (auto& [pos, state] : rec.stateChanges)
        grid.at(pos.first, pos.second).state = state;

    if (rec.wallRemoval.has_value()) {
        auto [a, b] = rec.wallRemoval.value();
        grid.removeWall(a.first, a.second, b.first, b.second);
    }

    return isDone();
}

bool MazeGenerator::isDone() const {
    return currentStep_ >= static_cast<int>(steps_.size());
}

void MazeGenerator::reset() {
    steps_.clear();
    currentStep_ = 0;
}
