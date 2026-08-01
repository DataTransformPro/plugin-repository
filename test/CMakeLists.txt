cmake_minimum_required(VERSION 4.2)

set(CHART_LIB_SOURCES
        ../src/chart/core/Axis.cpp
        ../src/chart/core/Axis.h
        ../src/chart/core/MathUtil.cpp
        ../src/chart/core/MathUtil.h
        ../src/chart/core/Plot.cpp
        ../src/chart/core/Plot.h
        ../src/chart/core/BarPlot.cpp
        ../src/chart/core/BarPlot.h
        ../src/chart/core/ScatterPlot.cpp
        ../src/chart/core/ScatterPlot.h
        ../src/chart/core/CurvedLinePlot.cpp
        ../src/chart/core/CurvedLinePlot.h
        ../src/chart/core/ChartWidget.cpp
        ../src/chart/core/ChartWidget.h
        ../src/chart/core/DataSeries.h
        ../src/chart/core/SeriesSummary.h
)

set(CHART_QT_LIBS
        Qt6::Widgets
        Qt6::Gui
        Qt6::Core
)

add_executable(run_chart_demo
        runner/mainDemoPlots.cpp
        ${CHART_LIB_SOURCES}
)

add_executable(run_plugin_demo
        runner/mainPluginPlots.cpp
        ${CHART_LIB_SOURCES}
)

target_link_libraries(run_chart_demo PRIVATE
        ${CHART_QT_LIBS}
)

target_link_libraries(run_plugin_demo PRIVATE
        ${CHART_QT_LIBS}
)

add_executable(chart_code_tests
        chart/TestMain.cpp
        chart/DataSeriesTest.cpp
        ${CHART_LIB_SOURCES}
        chart/AxisTest.cpp
        chart/MathUtilTest.cpp
        chart/PlotTest.cpp
        chart/BarPlotTest.cpp
        chart/ScatterPlotTest.cpp
        chart/ChartWidgetTest.cpp
        chart/SeriesSummaryTest.cpp
)

target_include_directories(chart_code_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src/chart/core
)

target_link_libraries(chart_code_tests PRIVATE
        Catch2::Catch2
        Qt6::Test
        ${CHART_QT_LIBS}
)


include(Catch)
catch_discover_tests(chart_code_tests)
