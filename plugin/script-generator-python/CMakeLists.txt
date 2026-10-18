cmake_minimum_required(VERSION 4.2)
project(script_generator_python_plugin)

# repo root: two levels up from this plugin's own directory (<repo>/plugin/script-generator-python)
get_filename_component(REPO_ROOT "${CMAKE_SOURCE_DIR}/../.." ABSOLUTE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# the plugin's own release version, independent of the interface version; split
# into numeric parts for PythonScriptPlugin::version()
set(DTP_PYTHON_SCRIPT_GENERATOR_VERSION "0.1.0")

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

set(SOURCE
        src/plugin/PythonScriptPlugin.cpp
        src/plugin/PythonScriptPlugin.h
        src/plugin/PythonScriptPlugin.json.in
        src/generator/PythonScriptGenerator.cpp
        src/generator/PythonScriptGenerator.h
        src/generator/PythonScriptWriter.cpp
        src/generator/PythonScriptWriter.h
)
add_library(script_generator_python_plugin SHARED
        ${SOURCE}
)

# interface IIDs come from plugin-api's DTP_PLUGIN_VERSION, the same value its
# Q_DECLARE_INTERFACE IIDs use, so the plugin metadata json that Q_PLUGIN_METADATA
# embeds can't drift from them. moc finds the generated json via the include path
if(NOT DEFINED DTP_PLUGIN_VERSION)
    message(FATAL_ERROR "plugin_api did not define DTP_PLUGIN_VERSION")
endif()
configure_file(src/plugin/PythonScriptPlugin.json.in
        ${CMAKE_CURRENT_BINARY_DIR}/PythonScriptGenerator.json @ONLY)
target_include_directories(script_generator_python_plugin PRIVATE ${CMAKE_CURRENT_BINARY_DIR})


if(NOT DTP_PYTHON_SCRIPT_GENERATOR_VERSION MATCHES "^(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)\\.(0|[1-9][0-9]*)$")
    message(FATAL_ERROR "DTP_PYTHON_SCRIPT_GENERATOR_VERSION must be major.minor.patch, got '${DTP_PYTHON_SCRIPT_GENERATOR_VERSION}'")
endif()
target_compile_definitions(script_generator_python_plugin PRIVATE
        DTP_PYTHON_SCRIPT_GENERATOR_VERSION_MAJOR=${CMAKE_MATCH_1}
        DTP_PYTHON_SCRIPT_GENERATOR_VERSION_MINOR=${CMAKE_MATCH_2}
        DTP_PYTHON_SCRIPT_GENERATOR_VERSION_PATCH=${CMAKE_MATCH_3})

target_link_libraries(script_generator_python_plugin
        Qt::Core
        Qt::Widgets
        Qt::Gui
        plugin_api
)

# drop the "lib" prefix CMake adds by default on macOS/Linux, so the built
# artifact is named script_generator_python_plugin.dylib instead of
# libscript_generator_python_plugin.dylib
set_target_properties(script_generator_python_plugin PROPERTIES PREFIX "")

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    find_package(Catch2 3 REQUIRED)

    add_executable(script_generator_python_plugin_test
            src/test/TestMain.cpp
            src/test/generator/PythonScriptWriterTest.cpp
            src/test/generator/PythonScriptGeneratorTest.cpp
            src/generator/PythonScriptGenerator.cpp
            src/generator/PythonScriptGenerator.h
            src/generator/PythonScriptWriter.cpp
            src/generator/PythonScriptWriter.h
    )

    target_include_directories(script_generator_python_plugin_test PRIVATE
            ${CMAKE_SOURCE_DIR}/src
    )

    target_link_libraries(script_generator_python_plugin_test PRIVATE
            Catch2::Catch2
            Qt::Core
            Qt::Gui
            Qt::Widgets
            plugin_api
    )

    include(Catch)
    catch_discover_tests(script_generator_python_plugin_test)
endif()


#-----------------------------------------------------
add_custom_command(TARGET script_generator_python_plugin POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:script_generator_python_plugin>
        ${REPO_ROOT}/pluginLibrary/$<TARGET_FILE_NAME:script_generator_python_plugin>
)
