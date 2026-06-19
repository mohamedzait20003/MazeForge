#pragma once

#include <QMainWindow>

class QLabel;
class QSlider;
class QSpinBox;
class QComboBox;
class MazeWidget;
class QPushButton;


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onGenerate();
    void onSolve();
    void onReset();
    void onGenerationFinished();
    void onSolvingFinished(bool found, int pathLength);
    void onSpeedChanged(int value);

private:
    MazeWidget*  mazeWidget_;
    QComboBox*   generatorCombo_;
    QComboBox*   solverCombo_;
    QSpinBox*    sizeSpinBox_;
    QSlider*     speedSlider_;
    QPushButton* generateBtn_;
    QPushButton* solveBtn_;
    QPushButton* resetBtn_;
    QLabel*      statusLabel_;
};
