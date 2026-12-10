include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(bmp_basic_class_tests bmp_basic_class_tests.cpp)
target_include_directories(bmp_basic_class_tests PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(bmp_basic_class_tests 
                      PRIVATE
                      GTest::gtest_main
                      bmp)

include(GoogleTest)
gtest_discover_tests(bmp_basic_class_tests)