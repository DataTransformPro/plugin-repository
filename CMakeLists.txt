cmake_minimum_required(VERSION 4.2)
project(kernel_density_plugin)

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
        GIT_TAG 0.11
)
FetchContent_MakeAvailable(plugin_api)


add_library(kernel_density_plugin SHARED
        src/chart/core/ChartWidget.cpp
        src/chart/core/ChartWidget.h
        src/chart/core/Plot.cpp
        src/chart/core/Plot.h
        src/chart/core/DataSeries.h
        src/chart/core/Axis.h
        src/chart/core/SeriesSummary.h
        src/chart/core/Axis.cpp
        src/chart/core/MathUtil.h
        src/chart/core/MathUtil.cpp
        src/chart/core/BarPlot.cpp
        src/chart/core/BarPlot.h
        src/chart/core/ScatterPlot.cpp
        src/chart/core/ScatterPlot.h
        src/chart/core/CurvedLinePlot.cpp
        src/chart/core/CurvedLinePlot.h
        src/chart/plugin/KernelDensityPlugin.cpp
        src/chart/plugin/KernelDensityPlugin.h
        src/interface/WidgetPlugin.h
        src/interface/KernelDensityInterface.h
)

target_link_libraries(kernel_density_plugin
        Qt::Core
        Qt::Widgets
        Qt::Gui
        plugin_api
)

# drop the "lib" prefix CMake adds by default on macOS/Linux, so the built
# artifact is named kernel_density_plugin.dylib instead of
# libkernel_density_plugin.dylib
set_target_properties(kernel_density_plugin PROPERTIES PREFIX "")

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)
    add_subdirectory(test)
endif()


#-----------------------------------------------------
# Post Build Actions
#-----------------------------------------------------
add_custom_command(TARGET kernel_density_plugin POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:kernel_density_plugin>
        ${CMAKE_SOURCE_DIR}/pluginLibrary/$<TARGET_FILE_NAME:kernel_density_plugin>
)