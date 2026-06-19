#pragma once
#include "gui/grid.h"
#include "utils/mazegenerator.h"
#include "utils/mazesolver.h"
#include <QWidget>
#include <QTimer>
#include <memory>

enum class GeneratorType { RecursiveDFS, Prims, Kruskals };
enum class SolverType    { BFS, DFS };

class MazeWidget : public QWidget {
    Q_OBJECT
public:
    explicit MazeWidget(QWidget* parent = nullptr);

    void startGeneration(GeneratorType type, int size);
    void startSolving(SolverType type);
    void reset();
    void setAnimationInterval(int ms);

signals:
    void generationFinished();
    void solvingFinished(bool found, int pathLength);

protected:
    void paintEvent(QPaintEvent*) override;
    void resizeEvent(QResizeEvent*) override;

private slots:
    void onTimerTick();

private:
    enum class Phase { Idle, Generating, Solving };

    Grid  grid_;
    std::unique_ptr<MazeGenerator> generator_;
    std::unique_ptr<MazeSolver>    solver_;
    QTimer* animTimer_;
    Phase   phase_    = Phase::Idle;
    int     cellSize_ = 20;
    int     interval_ = 30;

    void recalcCellSize();
    QColor colorForState(Cell::State s) const;
};
