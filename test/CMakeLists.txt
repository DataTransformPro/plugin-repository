add_executable(chart_code_tests
        chart/TestMain.cpp
        chart/DataSeriesTest.cpp
        ../src/chart/Axis.cpp
        ../src/chart/Axis.h
        ../src/chart/MathUtil.cpp
        ../src/chart/MathUtil.h
        ../src/chart/Plot.cpp
        ../src/chart/Plot.h
        ../src/chart/BarPlot.cpp
        ../src/chart/BarPlot.h
        ../src/chart/ScatterPlot.cpp
        ../src/chart/ScatterPlot.h
        ../src/chart/ChartWidget.cpp
        ../src/chart/ChartWidget.h
        ../src/chart/DataSeries.h
        ../src/chart/SeriesSummary.h
        chart/AxisTest.cpp
        chart/MathUtilTest.cpp
        chart/PlotTest.cpp
        chart/BarPlotTest.cpp
        chart/ScatterPlotTest.cpp
        chart/ChartWidgetTest.cpp
        chart/SeriesSummaryTest.cpp
)

target_include_directories(chart_code_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src/chart
)

target_link_libraries(chart_code_tests PRIVATE
        Catch2::Catch2
        Qt6::Test
        Qt6::Widgets
        Qt6::Gui
        Qt6::Core
)

include(Catch)
catch_discover_tests(chart_code_tests)
