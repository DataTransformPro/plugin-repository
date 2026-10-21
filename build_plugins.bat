@echo off
rem Configure and build every plugin under plugin\ with CMake + make (or Ninja if make is missing)
rem Usage: build_plugins.bat [Debug|Release|RelWithDebInfo|MinSizeRel]  (default: Release)
rem Set QTDIR to the Qt kit matching your compiler first, e.g. C:\Qt\6.11.0\msvc2022_64
setlocal EnableExtensions EnableDelayedExpansion

where cmake >nul 2>&1
if errorlevel 1 (
    echo Error: cmake not found in PATH. 1>&2
    exit /b 1
)

rem prefer make, fall back to ninja; "MinGW Makefiles" is CMake's generator for a make
rem run from cmd.exe (it looks for mingw32-make by default, so point it at make)
where make >nul 2>&1
if not errorlevel 1 (
    set GENERATOR_ARGS=-G "MinGW Makefiles" -DCMAKE_MAKE_PROGRAM=make
) else (
    where ninja >nul 2>&1
    if errorlevel 1 (
        echo Error: neither make nor ninja found in PATH. 1>&2
        exit /b 1
    )
    set GENERATOR_ARGS=-G Ninja
)

rem optional Qt kit, e.g. set QTDIR=C:\Qt\6.11.0\msvc2022_64 - lets CMake find Qt6 and
rem puts its DLLs on PATH so catch_discover_tests can run the test exes after linking
set "CMAKE_EXTRA_ARGS="
if defined QTDIR (
    if not exist "!QTDIR!\bin\" (
        echo Error: QTDIR bin directory not found: !QTDIR!\bin 1>&2
        exit /b 1
    )
    set "PATH=!QTDIR!\bin;!PATH!"
    set "CMAKE_EXTRA_ARGS="-DCMAKE_PREFIX_PATH=!QTDIR!""
)

set "BUILD_TYPE=%~1"
if "%BUILD_TYPE%"=="" set "BUILD_TYPE=Release"
set "REPO_ROOT=%~dp0"
set "REPO_ROOT=%REPO_ROOT:~0,-1%"

rem kept separate from the IDE's build-debug\ dirs so the two don't fight over one cache
rem (variable substitution is case-insensitive, so this lowercases BUILD_TYPE)
set "BUILD_TYPE_LOWER=%BUILD_TYPE%"
for %%C in (a b c d e f g h i j k l m n o p q r s t u v w x y z) do (
    set "BUILD_TYPE_LOWER=!BUILD_TYPE_LOWER:%%C=%%C!"
)
set "BUILD_SUBDIR=build\%BUILD_TYPE_LOWER%"

for /d %%P in ("%REPO_ROOT%\plugin\*") do (
    if exist "%%~fP\CMakeLists.txt" (
        echo ==^> Building %%~nxP ^(%BUILD_TYPE%^)
        rem only pick a generator for a fresh build dir; an existing cache (e.g. from
        rem build_plugins.sh, which uses Ninja) keeps its own, since CMake can't switch
        set "GEN_ARGS="
        if not exist "%%~fP\%BUILD_SUBDIR%\CMakeCache.txt" set "GEN_ARGS=!GENERATOR_ARGS!"
        cmake -S "%%~fP" -B "%%~fP\%BUILD_SUBDIR%" !GEN_ARGS! -DCMAKE_BUILD_TYPE="%BUILD_TYPE%" %CMAKE_EXTRA_ARGS%
        if errorlevel 1 exit /b 1
        cmake --build "%%~fP\%BUILD_SUBDIR%" --parallel
        if errorlevel 1 exit /b 1
    )
)

echo Built plugins copied to %REPO_ROOT%\pluginLibrary
endlocal
