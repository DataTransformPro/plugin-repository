cmake_minimum_required(VERSION 4.2)

# MSVC headers and libraries for builds outside a vcvars environment (e.g. Git Bash);
# skipped when vcvars has already set INCLUDE/LIB. Must come before project() so
# the compiler checks see them
if(CMAKE_HOST_WIN32 AND NOT DEFINED ENV{VCToolsInstallDir})
    set(MSVC_TOOLS_DIR "C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Tools/MSVC/14.51.36231")
    set(WINSDK_DIR "C:/Program Files (x86)/Windows Kits/10")
    set(WINSDK_VERSION "10.0.26100.0")

    # pin MSVC so IDEs (e.g. CLion) do not pick their bundled MinGW, which cannot link
    # against the msvc2022_64 Qt kit or the vcpkg x64-windows packages
    set(CMAKE_C_COMPILER "${MSVC_TOOLS_DIR}/bin/Hostx64/x64/cl.exe" CACHE FILEPATH "")
    set(CMAKE_CXX_COMPILER "${MSVC_TOOLS_DIR}/bin/Hostx64/x64/cl.exe" CACHE FILEPATH "")

    set(CMAKE_RC_COMPILER "${WINSDK_DIR}/bin/${WINSDK_VERSION}/x64/rc.exe" CACHE FILEPATH "")
    set(CMAKE_MT "${WINSDK_DIR}/bin/${WINSDK_VERSION}/x64/mt.exe" CACHE FILEPATH "")

    set(MSVC_INCLUDE_DIRS
            "${MSVC_TOOLS_DIR}/include"
            "${WINSDK_DIR}/Include/${WINSDK_VERSION}/ucrt"
            "${WINSDK_DIR}/Include/${WINSDK_VERSION}/um"
            "${WINSDK_DIR}/Include/${WINSDK_VERSION}/shared"
            "${WINSDK_DIR}/Include/${WINSDK_VERSION}/winrt"
            "${WINSDK_DIR}/Include/${WINSDK_VERSION}/cppwinrt")
    set(MSVC_LIB_DIRS
            "${MSVC_TOOLS_DIR}/lib/x64"
            "${WINSDK_DIR}/Lib/${WINSDK_VERSION}/ucrt/x64"
            "${WINSDK_DIR}/Lib/${WINSDK_VERSION}/um/x64")

    foreach(lang C CXX RC)
        set(CMAKE_${lang}_STANDARD_INCLUDE_DIRECTORIES ${MSVC_INCLUDE_DIRS})
        set(CMAKE_${lang}_STANDARD_LINK_DIRECTORIES ${MSVC_LIB_DIRS})
        list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES
                CMAKE_${lang}_STANDARD_INCLUDE_DIRECTORIES
                CMAKE_${lang}_STANDARD_LINK_DIRECTORIES)
    endforeach()
endif()

# Qt msvc2022_64 kit and vcpkg packages (Catch2) are not in any default prefix on Windows
if(CMAKE_HOST_WIN32)
    list(APPEND CMAKE_PREFIX_PATH
            "C:/Qt612b/6.12.0/msvc2022_64"
            "C:/Users/smerz/tool/vcpkg/installed/x64-windows")
elseif(CMAKE_HOST_LINUX)
    # Qt Online Installer kit in the home folder; the distro's Qt is older than 6.11
    list(APPEND CMAKE_PREFIX_PATH "$ENV{HOME}/Qt/6.12.0/gcc_64")
endif()

project(kernel_density_plugin)

# repo root: two levels up from this plugin's own directory (<repo>/plugin/kernel-density)
get_filename_component(REPO_ROOT "${CMAKE_SOURCE_DIR}/../.." ABSOLUTE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# the plugin's own release version, independent of the interface version; split
# into numeric parts for KernelDensityPlugin::version()
set(DTP_KDE_PLUGIN_VERSION "0.10.1")

find_package(Qt6 6.11...<6.13 COMPONENTS
        Core
        Gui
        Widgets
        Test
        REQUIRED)

include(FetchContent)
FetchContent_Declare(
        plugin_api
        GIT_REPOSITORY git@github.com:DataTransformPro/plugin-api.git
        GIT_TAG 0.31
)
FetchContent_MakeAvailable(plugin_api)


add_library(kernel_density_plugin SHARED
        src/chart/core/ChartWidget.cpp
        src/chart/core/ChartWidget.h
        src/chart/core/Plot.cpp
        src/chart/core/Plot.h
        src/chart/core/DualAxisPlot.cpp
        src/chart/core/DualAxisPlot.h
        src/chart/core/DataSeries.h
        src/chart/core/Axis.h
        src/chart/core/SeriesSummary.h
        src/chart/core/Axis.cpp
        src/chart/core/MathUtil.h
        src/chart/core/MathUtil.cpp
        src/chart/core/CurvedLinePlot.cpp
        src/chart/core/CurvedLinePlot.h
        src/plugin/KernelDensityPlugin.cpp
        src/plugin/KernelDensityPlugin.h
        src/plugin/KernelDensityPlugin.json.in
)

# interface IIDs come from plugin-api's DTP_PLUGIN_VERSION, the same value its
# Q_DECLARE_INTERFACE IIDs use, so the plugin metadata json that Q_PLUGIN_METADATA
# embeds can't drift from them. moc finds the generated json via the include path
if(NOT DEFINED DTP_PLUGIN_VERSION)
    message(FATAL_ERROR "plugin_api did not define DTP_PLUGIN_VERSION")
endif()
configure_file(src/plugin/KernelDensityPlugin.json.in
        ${CMAKE_CURRENT_BINARY_DIR}/KernelDensityPlugin.json @ONLY)
target_include_directories(kernel_density_plugin PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

if(NOT DTP_KDE_PLUGIN_VERSION MATCHES "^(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)$")
    message(FATAL_ERROR "DTP_KDE_PLUGIN_VERSION must be major.minor.patch, got '${DTP_KDE_PLUGIN_VERSION}'")
endif()
target_compile_definitions(kernel_density_plugin PRIVATE
        DTP_KDE_PLUGIN_VERSION_MAJOR=${CMAKE_MATCH_1}
        DTP_KDE_PLUGIN_VERSION_MINOR=${CMAKE_MATCH_2}
        DTP_KDE_PLUGIN_VERSION_PATCH=${CMAKE_MATCH_3})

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

set(BUILD_TESTING ON CACHE BOOL "Build tests" FORCE)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)

    set(CHART_LIB_SOURCES
            src/chart/core/Axis.cpp
            src/chart/core/Axis.h
            src/chart/core/MathUtil.cpp
            src/chart/core/MathUtil.h
            src/chart/core/Plot.cpp
            src/chart/core/Plot.h
            src/chart/core/DualAxisPlot.cpp
            src/chart/core/DualAxisPlot.h
            src/chart/core/BarPlot.cpp
            src/chart/core/BarPlot.h
            src/chart/core/ScatterPlot.cpp
            src/chart/core/ScatterPlot.h
            src/chart/core/CurvedLinePlot.cpp
            src/chart/core/CurvedLinePlot.h
            src/chart/core/ChartWidget.cpp
            src/chart/core/ChartWidget.h
            src/chart/core/DataSeries.h
            src/chart/core/SeriesSummary.h
    )

    set(CHART_QT_LIBS
            Qt6::Widgets
            Qt6::Gui
            Qt6::Core
    )

    add_executable(run_chart_demo
            test/runner/runDemoPlots.cpp
            ${CHART_LIB_SOURCES}
    )

    add_executable(kernel_plugin_runner
            test/runner/runKernelPlot.cpp
            ${CHART_LIB_SOURCES}
    )

    target_link_libraries(run_chart_demo PRIVATE
            ${CHART_QT_LIBS}
    )

    target_include_directories(kernel_plugin_runner PRIVATE
            ${CMAKE_SOURCE_DIR}
    )

    target_link_libraries(kernel_plugin_runner PRIVATE
            ${CHART_QT_LIBS}
            plugin_api
    )

    # kernel_plugin_runner loads kernel_density_plugin.dylib from PLUGIN_LIBRARY_DIR
    # at runtime via QPluginLoader, so make sure the plugin is built (and
    # copied there by kernel_density_plugin_copy) before the demo runs
    add_dependencies(kernel_plugin_runner kernel_density_plugin_copy)
    target_compile_definitions(kernel_plugin_runner PRIVATE PLUGIN_LIBRARY_DIR="${REPO_ROOT}/pluginLibrary")

    add_executable(kernel_density_plugin_test
            test/TestMain.cpp
            test/chart/core/AxisTest.cpp
            test/chart/core/BarPlotTest.cpp
            test/chart/core/ChartWidgetTest.cpp
            test/chart/core/CurvedLinePlotTest.cpp
            test/chart/core/DataSeriesTest.cpp
            test/chart/core/MathUtilTest.cpp
            test/chart/core/PlotTest.cpp
            test/chart/core/ScatterPlotTest.cpp
            test/chart/core/SeriesSummaryTest.cpp
            test/plugin/KernelDensityPluginTest.cpp
            ${CHART_LIB_SOURCES}
    )

    target_include_directories(kernel_density_plugin_test PRIVATE
            ${CMAKE_SOURCE_DIR}/src/chart/core
            ${CMAKE_SOURCE_DIR}
    )

    target_link_libraries(kernel_density_plugin_test PRIVATE
            Catch2::Catch2
            Qt6::Test
            ${CHART_QT_LIBS}
            plugin_api
    )

    # KernelDensityPluginTest loads kernel_density_plugin.dylib from
    # PLUGIN_LIBRARY_DIR at runtime via QPluginLoader, so make sure the plugin is
    # built (and copied there by kernel_density_plugin_copy) before the test runs
    add_dependencies(kernel_density_plugin_test kernel_density_plugin_copy)

    include(Catch)
    catch_discover_tests(kernel_density_plugin_test)

    target_compile_definitions(kernel_density_plugin_test PRIVATE PLUGIN_LIBRARY_DIR="${REPO_ROOT}/pluginLibrary")
endif()


#-----------------------------------------------------
# Post Build Actions
#-----------------------------------------------------
# a target rather than a POST_BUILD step, which would only run when the plugin is relinked
add_custom_target(kernel_density_plugin_copy ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory ${REPO_ROOT}/pluginLibrary
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:kernel_density_plugin>
        ${REPO_ROOT}/pluginLibrary/$<TARGET_FILE_NAME:kernel_density_plugin>
)
add_dependencies(kernel_density_plugin_copy kernel_density_plugin)
