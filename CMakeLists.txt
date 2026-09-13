cmake_minimum_required(VERSION 3.16)
project(Calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable(Calculator
    main.cpp
    calculator.cpp
)

target_link_libraries(Calculator Qt5::Widgets)
