cmake_minimum_required(VERSION 3.22)
project(MazeForge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Test)

set(SOURCES
    src/main.cpp
    src/gui/mainwindow.cpp
    src/gui/mazewidget.cpp
    src/gui/grid.cpp
    src/utils/mazegenerator.cpp
    src/utils/mazesolver.cpp
    src/utils/bfssolver.cpp
    src/utils/dfssolver.cpp
    src/algorithms/recursivedfs.cpp
    src/algorithms/prismalgorithm.cpp
    src/algorithms/kruskalsalgorithm.cpp
)

# Explicitly list Q_OBJECT headers so AUTOMOC processes them
set(MOC_HEADERS
    include/gui/mainwindow.h
    include/gui/mazewidget.h
    include/utils/mazegenerator.h
    include/utils/mazesolver.h
    include/utils/bfssolver.h
    include/utils/dfssolver.h
    include/algorithms/recursivedfs.h
    include/algorithms/prismalgorithm.h
    include/algorithms/kruskalsalgorithm.h
)

qt_add_executable(MazeForge ${SOURCES} ${MOC_HEADERS})

target_include_directories(MazeForge PRIVATE include)

target_link_libraries(MazeForge PRIVATE Qt6::Widgets)

# ---- Tests ----
set(TEST_SOURCES
    tests/test_maze.cpp
    src/gui/grid.cpp
    src/utils/mazegenerator.cpp
    src/utils/mazesolver.cpp
    src/utils/bfssolver.cpp
    src/utils/dfssolver.cpp
    src/algorithms/recursivedfs.cpp
    src/algorithms/prismalgorithm.cpp
    src/algorithms/kruskalsalgorithm.cpp
)

set(TEST_MOC_HEADERS
    include/utils/mazegenerator.h
    include/utils/mazesolver.h
    include/utils/bfssolver.h
    include/utils/dfssolver.h
    include/algorithms/recursivedfs.h
    include/algorithms/prismalgorithm.h
    include/algorithms/kruskalsalgorithm.h
)

qt_add_executable(MazeForge_tests ${TEST_SOURCES} ${TEST_MOC_HEADERS})
target_include_directories(MazeForge_tests PRIVATE include)
target_link_libraries(MazeForge_tests PRIVATE Qt6::Test Qt6::Widgets)

enable_testing()
add_test(NAME MazeTests COMMAND MazeForge_tests)
