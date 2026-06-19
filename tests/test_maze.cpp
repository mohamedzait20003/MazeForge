#include <queue>
#include <QtTest/QtTest>

#include "gui/grid.h"
#include "utils/bfssolver.h"
#include "utils/dfssolver.h"
#include "algorithms/recursivedfs.h"
#include "algorithms/prismalgorithm.h"
#include "algorithms/kruskalsalgorithm.h"

static int reachableCount(const Grid& g) {
    int rows = g.rows(), cols = g.cols();
    std::vector<std::vector<bool>> seen(rows, std::vector<bool>(cols, false));
    std::queue<std::pair<int,int>> q;
    q.push({0,0});
    seen[0][0] = true;
    int n = 1;
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        const Cell& cell = g.at(r, c);
        auto tryPush = [&](int nr, int nc, bool wall) {
            if (g.inBounds(nr,nc) && !wall && !seen[nr][nc]) {
                seen[nr][nc] = true; ++n; q.push({nr,nc});
            }
        };
        tryPush(r-1, c,   cell.wallTop);
        tryPush(r+1, c,   cell.wallBottom);
        tryPush(r,   c-1, cell.wallLeft);
        tryPush(r,   c+1, cell.wallRight);
    }
    return n;
}

// ---- Grid tests -------------------------------------------------------

class TestGrid : public QObject {
    Q_OBJECT
private slots:
    void resetInitializesAllCells() {
        Grid g(5, 5);
        QCOMPARE(g.rows(), 5);
        QCOMPARE(g.cols(), 5);
        for (int r = 0; r < 5; ++r)
            for (int c = 0; c < 5; ++c) {
                const Cell& cell = g.at(r, c);
                QCOMPARE(cell.row, r);
                QCOMPARE(cell.col, c);
                QVERIFY(cell.wallTop);
                QVERIFY(cell.wallBottom);
                QVERIFY(cell.wallLeft);
                QVERIFY(cell.wallRight);
                QCOMPARE(cell.state, Cell::State::Unvisited);
            }
    }

    void removeWallRight() {
        Grid g(3, 3);
        g.removeWall(1, 0, 1, 1);
        QVERIFY(!g.at(1,0).wallRight);
        QVERIFY(!g.at(1,1).wallLeft);
        QVERIFY(g.at(1,0).wallTop);
        QVERIFY(g.at(1,0).wallBottom);
    }

    void removeWallDown() {
        Grid g(3, 3);
        g.removeWall(0, 1, 1, 1);
        QVERIFY(!g.at(0,1).wallBottom);
        QVERIFY(!g.at(1,1).wallTop);
    }

    void inBoundsCorners() {
        Grid g(4, 4);
        QVERIFY( g.inBounds(0, 0));
        QVERIFY( g.inBounds(3, 3));
        QVERIFY(!g.inBounds(-1, 0));
        QVERIFY(!g.inBounds(0, -1));
        QVERIFY(!g.inBounds(4, 0));
        QVERIFY(!g.inBounds(0, 4));
    }

    void neighborCountsByPosition() {
        Grid g(3, 3);
        QCOMPARE(g.neighbors(0,0).size(), std::size_t(2)); // corner
        QCOMPARE(g.neighbors(0,1).size(), std::size_t(3)); // edge
        QCOMPARE(g.neighbors(1,1).size(), std::size_t(4)); // center
    }
};

// ---- Generator tests --------------------------------------------------

class TestGenerators : public QObject {
    Q_OBJECT
private slots:
    void recursiveDFSIsFullyConnected() {
        Grid g(12, 12);
        RecursiveDFS gen;
        gen.initialize(g);
        while (!gen.isDone()) gen.step(g);
        QCOMPARE(reachableCount(g), 12 * 12);
    }

    void primsIsFullyConnected() {
        Grid g(12, 12);
        PrimsAlgorithm gen;
        gen.initialize(g);
        while (!gen.isDone()) gen.step(g);
        QCOMPARE(reachableCount(g), 12 * 12);
    }

    void kruskalsIsFullyConnected() {
        Grid g(12, 12);
        KruskalsAlgorithm gen;
        gen.initialize(g);
        while (!gen.isDone()) gen.step(g);
        QCOMPARE(reachableCount(g), 12 * 12);
    }

    void generatorIsDoneAfterAllSteps() {
        Grid g(5, 5);
        RecursiveDFS gen;
        gen.initialize(g);
        while (!gen.isDone()) gen.step(g);
        QVERIFY(gen.isDone());
    }
};

// ---- Solver tests -----------------------------------------------------

static Grid buildMaze(int n) {
    Grid g(n, n);
    RecursiveDFS gen;
    gen.initialize(g);
    while (!gen.isDone()) gen.step(g);
    // reset cell states so solvers start clean
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            g.at(r,c).state = Cell::State::Visited;
    return g;
}

static int countState(const Grid& g, Cell::State s) {
    int n = 0;
    for (int r = 0; r < g.rows(); ++r)
        for (int c = 0; c < g.cols(); ++c)
            if (g.at(r,c).state == s) ++n;
    return n;
}

class TestSolvers : public QObject {
    Q_OBJECT
private slots:
    void bfsFindsPath() {
        Grid g = buildMaze(8);
        BFSSolver solver;
        solver.initialize(g, {0,0}, {7,7});
        while (!solver.isDone()) solver.step(g);
        QVERIFY(countState(g, Cell::State::OnPath) > 0);
    }

    void dfsFindsPath() {
        Grid g = buildMaze(8);
        DFSSolver solver;
        solver.initialize(g, {0,0}, {7,7});
        while (!solver.isDone()) solver.step(g);
        QVERIFY(countState(g, Cell::State::OnPath) > 0);
    }

    void bfsPathIsShorterOrEqualToDfs() {
        // BFS guarantees shortest path; run both on the same maze
        Grid g = buildMaze(10);
        Grid g2 = g;  // copy for DFS

        BFSSolver bfs;
        bfs.initialize(g, {0,0}, {9,9});
        while (!bfs.isDone()) bfs.step(g);

        DFSSolver dfs;
        dfs.initialize(g2, {0,0}, {9,9});
        while (!dfs.isDone()) dfs.step(g2);

        int bfsLen = countState(g,  Cell::State::OnPath);
        int dfsLen = countState(g2, Cell::State::OnPath);
        QVERIFY(bfsLen > 0);
        QVERIFY(dfsLen > 0);
        QVERIFY(bfsLen <= dfsLen);
    }

    void solverIsDoneAfterAllSteps() {
        Grid g = buildMaze(5);
        BFSSolver solver;
        solver.initialize(g, {0,0}, {4,4});
        while (!solver.isDone()) solver.step(g);
        QVERIFY(solver.isDone());
    }
};

// ---- Main -------------------------------------------------------------

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    int status = 0;
    { TestGrid      t; status |= QTest::qExec(&t, argc, argv); }
    { TestGenerators t; status |= QTest::qExec(&t, argc, argv); }
    { TestSolvers   t; status |= QTest::qExec(&t, argc, argv); }
    return status;
}

#include "test_maze.moc"
