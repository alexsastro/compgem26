cmake_minimum_required(VERSION 3.5)
project(SegmentIntersection)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(SegmentIntersection
    main.cpp
    MainWindow.cpp
    MainWindow.h
    mainwindow.ui
    SegmentScene.cpp
    SegmentScene.h
    DraggablePoint.cpp
    DraggablePoint.h
)
target_link_libraries(SegmentIntersection PRIVATE Qt5::Widgets)
