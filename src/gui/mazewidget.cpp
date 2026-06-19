#include "gui/mazewidget.h"
#include "algorithms/recursivedfs.h"
#include "algorithms/prismalgorithm.h"
#include "algorithms/kruskalsalgorithm.h"
#include "utils/bfssolver.h"
#include "utils/dfssolver.h"
#include <QPainter>
#include <QResizeEvent>

MazeWidget::MazeWidget(QWidget* parent)
    : QWidget(parent), animTimer_(new QTimer(this))
{
    setMinimumSize(300, 300);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    connect(animTimer_, &QTimer::timeout, this, &MazeWidget::onTimerTick);
}

void MazeWidget::setAnimationInterval(int ms) {
    interval_ = ms;
    if (animTimer_->isActive())
        animTimer_->setInterval(ms);
}

void MazeWidget::startGeneration(GeneratorType type, int size) {
    animTimer_->stop();
    solver_.reset();

    grid_.reset(size, size);
    grid_.at(0, 0).state           = Cell::State::Start;
    grid_.at(size-1, size-1).state = Cell::State::End;

    switch (type) {
        case GeneratorType::RecursiveDFS: generator_ = std::make_unique<RecursiveDFS>(this);   break;
        case GeneratorType::Prims:        generator_ = std::make_unique<PrimsAlgorithm>(this);  break;
        case GeneratorType::Kruskals:     generator_ = std::make_unique<KruskalsAlgorithm>(this); break;
    }

    generator_->initialize(grid_);
    phase_ = Phase::Generating;
    recalcCellSize();
    animTimer_->start(interval_);
}

void MazeWidget::startSolving(SolverType type) {
    if (phase_ == Phase::Generating) return;
    animTimer_->stop();

    int rows = grid_.rows(), cols = grid_.cols();

    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            auto& cell = grid_.at(r, c);
            if (cell.state != Cell::State::Start && cell.state != Cell::State::End)
                cell.state = Cell::State::Visited;
        }

    switch (type) {
        case SolverType::BFS: solver_ = std::make_unique<BFSSolver>(this); break;
        case SolverType::DFS: solver_ = std::make_unique<DFSSolver>(this); break;
    }

    connect(solver_.get(), &MazeSolver::solved, this, [this](bool found) {
        int pathLen = 0;
        for (int r = 0; r < grid_.rows(); ++r)
            for (int c = 0; c < grid_.cols(); ++c)
                if (grid_.at(r,c).state == Cell::State::OnPath) ++pathLen;
        emit solvingFinished(found, pathLen);
    });

    solver_->initialize(grid_, {0, 0}, {rows-1, cols-1});
    phase_ = Phase::Solving;
    animTimer_->start(interval_);
}

void MazeWidget::reset() {
    animTimer_->stop();
    generator_.reset();
    solver_.reset();
    int n = grid_.rows() > 0 ? grid_.rows() : 20;
    grid_.reset(n, n);
    phase_ = Phase::Idle;
    update();
}

void MazeWidget::onTimerTick() {
    bool done = false;
    if (phase_ == Phase::Generating && generator_)
        done = generator_->step(grid_);
    else if (phase_ == Phase::Solving && solver_)
        done = solver_->step(grid_);

    update();

    if (done) {
        animTimer_->stop();

        if (phase_ == Phase::Generating) {
            grid_.at(0, 0).state = Cell::State::Start;
            grid_.at(grid_.rows()-1, grid_.cols()-1).state = Cell::State::End;
            phase_ = Phase::Idle;
            emit generationFinished();
        } else {
            phase_ = Phase::Idle;
        }
    }
}

QColor MazeWidget::colorForState(Cell::State s) const {
    switch (s) {
        case Cell::State::Unvisited:
            return QColor( 30,  30,  30);
        case Cell::State::InProgress:
            return QColor(255, 165,   0);
        case Cell::State::Visited:
            return QColor(200, 200, 200);
        case Cell::State::Frontier:
            return QColor(255, 220,  50);
        case Cell::State::SolverExplored:
            return QColor( 80, 160, 255);
        case Cell::State::OnPath:
            return QColor(255,  50,  50);
        case Cell::State::Start:
            return QColor( 50, 220,  80);
        case Cell::State::End:
            return QColor(220,  50, 220);
    }
    return Qt::white;
}

void MazeWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, false);
    p.fillRect(rect(), QColor(15, 15, 15));

    if (grid_.rows() == 0) return;

    const int cs = cellSize_;
    const QColor wallColor(255, 255, 255);

    for (int r = 0; r < grid_.rows(); ++r) {
        for (int c = 0; c < grid_.cols(); ++c) {
            const Cell& cell = grid_.at(r, c);
            int x = c * cs, y = r * cs;

            p.fillRect(x + 1, y + 1, cs - 1, cs - 1, colorForState(cell.state));

            p.setPen(QPen(wallColor, 1));

            if (cell.wallTop)
                p.drawLine(x, y, x + cs, y);

            if (cell.wallLeft)
                p.drawLine(x, y, x, y + cs);

            if (cell.wallBottom)
                p.drawLine(x, y + cs, x + cs, y + cs);
            
            if (cell.wallRight)
                p.drawLine(x + cs, y, x + cs, y + cs);
        }
    }
}

void MazeWidget::resizeEvent(QResizeEvent*) {
    recalcCellSize();
}

void MazeWidget::recalcCellSize() {
    if (grid_.rows() == 0)
        return;
    
    int w = width()  / grid_.cols();
    int h = height() / grid_.rows();
    cellSize_ = std::max(4, std::min(w, h));
}
