cmake_minimum_required(VERSION 3.5)
project(TurnPredicate)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(TurnPredicate
    main.cpp
    MainWindow.cpp
    MainWindow.h
    mainwindow.ui
    TurnScene.cpp
    TurnScene.h
    DraggablePoint.cpp
    DraggablePoint.h
)
target_link_libraries(TurnPredicate PRIVATE Qt5::Widgets)
