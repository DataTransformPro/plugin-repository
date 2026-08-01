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

add_executable(kernel_density_plugin_test
        chart/core/TestMain.cpp
        ${CHART_LIB_SOURCES}
        chart/core/AxisTest.cpp
        chart/core/MathUtilTest.cpp
        chart/core/PlotTest.cpp
        chart/core/BarPlotTest.cpp
        chart/core/ScatterPlotTest.cpp
        chart/core/ChartWidgetTest.cpp
        chart/core/DataSeriesTest.cpp
        chart/core/SeriesSummaryTest.cpp
        chart/plugin/KernelDensityPluginTest.cpp
)

target_include_directories(kernel_density_plugin_test PRIVATE
        ${CMAKE_SOURCE_DIR}/src/chart/core
)

target_link_libraries(kernel_density_plugin_test PRIVATE
        Catch2::Catch2
        Qt6::Test
        ${CHART_QT_LIBS}
        plugin_api
)

# KernelDensityPluginTest loads kernel_density_plugin.dylib from
# PLUGIN_LIBRARY_DIR at runtime via QPluginLoader, so make sure the plugin is
# built (and copied there by its own post-build step) before the test runs
add_dependencies(kernel_density_plugin_test kernel_density_plugin)

include(Catch)
catch_discover_tests(kernel_density_plugin_test)

target_compile_definitions(kernel_density_plugin_test PRIVATE PLUGIN_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/pluginLibrary")