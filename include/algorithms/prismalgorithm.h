#pragma once
#include "utils/mazegenerator.h"

class PrimsAlgorithm : public MazeGenerator {
    Q_OBJECT
public:
    explicit PrimsAlgorithm(QObject* parent = nullptr);
    void initialize(Grid& grid) override;
};
