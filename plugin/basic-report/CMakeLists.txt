cmake_minimum_required(VERSION 4.2)
project(basic_report_plugin)

# repo root: two levels up from this plugin's own directory (<repo>/plugin/basic-report)
get_filename_component(REPO_ROOT "${CMAKE_SOURCE_DIR}/../.." ABSOLUTE)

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
        GIT_TAG 0.23.5
)
FetchContent_MakeAvailable(plugin_api)

set(SOURCE
        src/plugin/BasicReportPlugin.cpp
        src/plugin/BasicReportPlugin.h
        src/report/Generator.cpp
        src/report/Generator.h
)
add_library(basic_report_plugin SHARED
        ${SOURCE}
)

target_link_libraries(basic_report_plugin
        Qt::Core
        Qt::Widgets
        Qt::Gui
        plugin_api
)

# drop the "lib" prefix CMake adds by default on macOS/Linux, so the built
# artifact is named basic_report_plugin.dylib instead of
# libbasic_report_plugin.dylib
set_target_properties(basic_report_plugin PROPERTIES PREFIX "")

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)

    add_executable(basic_report_plugin_test
            src/test/TestMain.cpp
            src/test/report/GeneratorTest.cpp
            src/report/Generator.cpp
            src/report/Generator.h
    )

    target_include_directories(basic_report_plugin_test PRIVATE
            ${CMAKE_SOURCE_DIR}/src
    )

    target_link_libraries(basic_report_plugin_test PRIVATE
            Catch2::Catch2
            Qt::Core
            Qt::Widgets
            Qt::Gui
            Qt::Test
            plugin_api
    )

    include(Catch)
    catch_discover_tests(basic_report_plugin_test)
endif()


#-----------------------------------------------------
add_custom_command(TARGET basic_report_plugin POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:basic_report_plugin>
        ${REPO_ROOT}/pluginLibrary/$<TARGET_FILE_NAME:basic_report_plugin>
)
