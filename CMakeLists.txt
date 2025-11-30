cmake_minimum_required(VERSION 4.0)
project(QTEST)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_PREFIX_PATH "/Users/mihailkostrica/Qt/6.10.0/macos/lib/cmake/Qt6")


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(QTEST main.cpp
        mainwindow.h
        mainwindow.cpp)
target_link_libraries(QTEST
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

