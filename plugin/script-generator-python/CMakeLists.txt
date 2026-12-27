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

set(BUILD_TESTING ON CACHE BOOL "Build tests" FORCE)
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
# a target rather than a POST_BUILD step, which would only run when the plugin is relinked
add_custom_target(script_generator_python_plugin_copy ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory ${REPO_ROOT}/pluginLibrary
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:script_generator_python_plugin>
        ${REPO_ROOT}/pluginLibrary/$<TARGET_FILE_NAME:script_generator_python_plugin>
)
add_dependencies(script_generator_python_plugin_copy script_generator_python_plugin)
