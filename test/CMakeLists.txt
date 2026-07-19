add_executable(chart_code_tests
        chart/DataSeriesTest.cpp
        ../src/chart/Axis.cpp
        ../src/chart/Axis.h
        ../src/chart/MathUtil.cpp
        ../src/chart/MathUtil.h
        chart/AxisTest.cpp
        chart/MathUtilTest.cpp
)

target_include_directories(chart_code_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src/chart
)

target_link_libraries(chart_code_tests PRIVATE
        Catch2::Catch2WithMain
        Qt6::Test
)

include(Catch)
catch_discover_tests(chart_code_tests)
