#pragma once

struct Cell {
    int row, col;

    bool wallTop    = true;
    bool wallBottom = true;
    bool wallLeft   = true;
    bool wallRight  = true;

    enum class State {
        Unvisited,
        InProgress,
        Visited,
        Frontier,
        SolverExplored,
        OnPath,
        Start,
        End
    };

    State state = State::Unvisited;
};
