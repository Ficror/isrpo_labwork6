include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(bmp_basic_class_tests bmp_basic_class_tests.cpp)
target_include_directories(bmp_basic_class_tests PUBLIC ${PROJECT_SOURCE_DIR}/lib)

add_executable(test-watermark test_watermark.cpp)
target_include_directories(test-watermark PUBLIC ${PROJECT_SOURCE_DIR}/lib)

target_link_libraries(bmp_basic_class_tests 
                      PRIVATE
                      GTest::gtest_main
                      bmp)

target_link_libraries(test-watermark
                      PRIVATE
                      GTest::gtest_main
                      bmp-watermark
                      bmp)
include(GoogleTest)
gtest_discover_tests(bmp_basic_class_tests)
add_test(NAME watermark COMMAND test-watermark)