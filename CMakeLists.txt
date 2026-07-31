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

include(FetchContent)
FetchContent_Declare(
        plugin_api
        GIT_REPOSITORY git@github.com:DataTransformPro/plugin-api.git
        GIT_TAG 0.1
)
FetchContent_MakeAvailable(plugin_api)


add_executable(chart_code
        src/chart/ChartWidget.cpp
        src/chart/ChartWidget.h
        src/chart/Plot.cpp
        src/chart/Plot.h
        src/chart/DataSeries.h
        src/chart/Axis.h
        src/chart/SeriesSummary.h
        src/chart/Axis.cpp
        src/chart/MathUtil.h
        src/chart/MathUtil.cpp
        src/chart/BarPlot.cpp
        src/chart/BarPlot.h
        src/chart/ScatterPlot.cpp
        src/chart/ScatterPlot.h
        src/chart/CurvedLinePlot.cpp
        src/chart/CurvedLinePlot.h
        src/chart/ChartPlugin.cpp
        src/chart/ChartPlugin.h
        src/interface/WidgetPlugin.h
        src/chart/main.cpp
)

target_link_libraries(chart_code
        Qt::Core
        Qt::Widgets
        Qt::Gui
        plugin_api
)

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)
    add_subdirectory(test)
endif()
