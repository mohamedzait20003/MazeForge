#include <QApplication>
#include <QPainter>
#include <QPixmap>
#include <QIcon>
#include "gui/mainwindow.h"

static QIcon createAppIcon() {
    QIcon icon;
    for (int sz : {16, 32, 48, 64}) {
        QPixmap pm(sz, sz);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);

        // Rounded dark background
        p.setBrush(QColor(20, 20, 30));
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(0, 0, sz, sz, sz / 7, sz / 7);

        // 4x4 maze grid
        const int N  = 4;
        const int cs = (sz - 4) / N;   // cell size
        const int off = (sz - N * cs) / 2;

        // Fixed path: S(0,0)→(1,0)→(2,0)→(2,1)→(3,1)→(3,2)→E(3,3)
        const bool isPath[N][N] = {
            {true,  false, false, false},
            {true,  false, false, false},
            {true,  true,  false, false},
            {false, true,  true,  true },
        };

        p.setPen(Qt::NoPen);
        for (int r = 0; r < N; ++r) {
            for (int c = 0; c < N; ++c) {
                QColor col;
                if      (r == 0 && c == 0) col = QColor( 50, 220,  80);  // start
                else if (r == 3 && c == 3) col = QColor(210,  50, 210);  // end
                else if (isPath[r][c])      col = QColor(200,  70,  70);  // path
                else                        col = QColor( 65,  65,  75);  // unvisited
                p.setBrush(col);
                p.drawRect(off + c*cs + 1, off + r*cs + 1, cs - 1, cs - 1);
            }
        }

        // Walls
        const int ww = std::max(1, sz / 32);
        p.setPen(QPen(QColor(210, 210, 210), ww));
        p.setBrush(Qt::NoBrush);

        // Outer border
        p.drawRect(off, off, N * cs, N * cs);

        // Internal walls (lambdas for clarity)
        auto V = [&](int r1, int r2, int col) { // vertical segment at x = off + col*cs
            p.drawLine(off + col*cs, off + r1*cs, off + col*cs, off + r2*cs);
        };
        auto H = [&](int c1, int c2, int row) { // horizontal segment at y = off + row*cs
            p.drawLine(off + c1*cs, off + row*cs, off + c2*cs, off + row*cs);
        };

        V(0, 2, 1);   // left side of col 1, rows 0-1
        V(0, 1, 2);   // left side of col 2, row 0
        V(0, 1, 3);   // left side of col 3, row 0
        V(1, 3, 2);   // left side of col 2, rows 1-2
        H(1, 4, 1);   // bottom of row 0, cols 1-3
        H(0, 2, 3);   // bottom of row 2, cols 0-1
        H(2, 4, 2);   // bottom of row 1, cols 2-3

        p.end();
        icon.addPixmap(pm);
    }
    return icon;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ZMaze");
    app.setWindowIcon(createAppIcon());

    MainWindow w;
    w.show();
    return app.exec();
}
