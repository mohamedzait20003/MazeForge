#pragma once
#include "utils/mazegenerator.h"

class KruskalsAlgorithm : public MazeGenerator {
    Q_OBJECT
public:
    explicit KruskalsAlgorithm(QObject* parent = nullptr);
    void initialize(Grid& grid) override;
};
