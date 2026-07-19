cmake_minimum_required(VERSION 4.2)
project(chart_code)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Test
        REQUIRED)


add_executable(chart_code
        src/chart/main.cpp
        src/chart/ChartWidget.cpp
        src/chart/ChartWidget.h
        src/chart/PlotWidget.cpp
        src/chart/PlotWidget.h
        src/chart/DataSeries.h
        src/chart/Axis.h
        src/chart/PlotType.h
        src/chart/SeriesSummary.h
        src/chart/Axis.cpp
        src/chart/MathUtil.h
        src/chart/MathUtil.cpp
)

target_link_libraries(chart_code
        Qt::Core
        Qt::Widgets
        Qt::Gui
)

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)
    add_subdirectory(test)
endif()
