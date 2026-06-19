#include <QLabel>
#include <QWidget>
#include <QSlider>
#include <QSpinBox>
#include <QGroupBox>
#include <QComboBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include "gui/mainwindow.h"
#include "gui/mazewidget.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MazeForge");
    resize(900, 650);

    auto* panel = new QWidget;
    auto* panelLayout = new QVBoxLayout(panel);
    panelLayout->setAlignment(Qt::AlignTop);
    panel->setFixedWidth(200);

    auto* genGroup = new QGroupBox("Generation");
    auto* genLayout = new QVBoxLayout(genGroup);
    generatorCombo_ = new QComboBox;
    generatorCombo_->addItems({"Recursive DFS", "Prim's", "Kruskal's"});
    genLayout->addWidget(generatorCombo_);

    sizeSpinBox_ = new QSpinBox;
    sizeSpinBox_->setRange(5, 100);
    sizeSpinBox_->setValue(20);
    sizeSpinBox_->setPrefix("Size: ");
    genLayout->addWidget(sizeSpinBox_);

    generateBtn_ = new QPushButton("Generate");
    genLayout->addWidget(generateBtn_);
    panelLayout->addWidget(genGroup);

    auto* solveGroup = new QGroupBox("Solving");
    auto* solveLayout = new QVBoxLayout(solveGroup);
    solverCombo_ = new QComboBox;
    solverCombo_->addItems({"BFS", "DFS"});
    solveLayout->addWidget(solverCombo_);

    solveBtn_ = new QPushButton("Solve");
    solveBtn_->setEnabled(false);
    solveLayout->addWidget(solveBtn_);
    panelLayout->addWidget(solveGroup);

    auto* speedGroup = new QGroupBox("Speed");
    auto* speedLayout = new QVBoxLayout(speedGroup);
    speedSlider_ = new QSlider(Qt::Horizontal);
    speedSlider_->setRange(1, 10);
    speedSlider_->setValue(5);
    speedLayout->addWidget(speedSlider_);
    panelLayout->addWidget(speedGroup);

    resetBtn_ = new QPushButton("Reset");
    panelLayout->addWidget(resetBtn_);

    statusLabel_ = new QLabel("Ready");
    statusLabel_->setWordWrap(true);
    panelLayout->addWidget(statusLabel_);

    mazeWidget_ = new MazeWidget;

    auto* central = new QWidget;
    auto* rootLayout = new QHBoxLayout(central);
    rootLayout->addWidget(panel);
    rootLayout->addWidget(mazeWidget_, 1);
    setCentralWidget(central);

    connect(generateBtn_, &QPushButton::clicked, this, &MainWindow::onGenerate);
    connect(solveBtn_, &QPushButton::clicked, this, &MainWindow::onSolve);
    connect(resetBtn_, &QPushButton::clicked, this, &MainWindow::onReset);
    connect(speedSlider_, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);
    connect(mazeWidget_, &MazeWidget::generationFinished, this, &MainWindow::onGenerationFinished);
    connect(mazeWidget_, &MazeWidget::solvingFinished, this, &MainWindow::onSolvingFinished);

    onSpeedChanged(speedSlider_->value());
}

void MainWindow::onGenerate() {
    generateBtn_->setEnabled(false);
    solveBtn_->setEnabled(false);
    resetBtn_->setEnabled(false);
    statusLabel_->setText("Generating…");

    GeneratorType type;
    switch (generatorCombo_->currentIndex()) {
        case 1:
            type = GeneratorType::Prims;
            break;
        
        case 2:
            type = GeneratorType::Kruskals;
            break;
        
        default:
            type = GeneratorType::RecursiveDFS;
            break;
    }

    mazeWidget_->startGeneration(type, sizeSpinBox_->value());
}

void MainWindow::onSolve() {
    generateBtn_->setEnabled(false);
    solveBtn_->setEnabled(false);
    resetBtn_->setEnabled(false);
    statusLabel_->setText("Solving…");

    SolverType type = (solverCombo_->currentIndex() == 0) ? SolverType::BFS : SolverType::DFS;
    mazeWidget_->startSolving(type);
}

void MainWindow::onReset() {
    mazeWidget_->reset();
    generateBtn_->setEnabled(true);
    solveBtn_->setEnabled(false);
    resetBtn_->setEnabled(true);
    statusLabel_->setText("Ready");
}

void MainWindow::onGenerationFinished() {
    generateBtn_->setEnabled(true);
    solveBtn_->setEnabled(true);
    resetBtn_->setEnabled(true);
    statusLabel_->setText("Generation done.\nPress Solve to continue.");
}

void MainWindow::onSolvingFinished(bool found, int pathLength) {
    generateBtn_->setEnabled(true);
    solveBtn_->setEnabled(true);
    resetBtn_->setEnabled(true);
    statusLabel_->setText(found ? QString("Solved!\nPath length: %1").arg(pathLength) : "No path found.");
}

void MainWindow::onSpeedChanged(int value) {
    int ms = 510 - value * 50;
    mazeWidget_->setAnimationInterval(ms);
}
