#pragma once
#include "utils/mazegenerator.h"

class RecursiveDFS : public MazeGenerator {
    Q_OBJECT
public:
    explicit RecursiveDFS(QObject* parent = nullptr);
    void initialize(Grid& grid) override;
};
