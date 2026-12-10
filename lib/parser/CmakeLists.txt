add_library(parser parser.cpp parser.h)
target_include_directories(bmp-watermark PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(parser PUBLIC bmp-watermark bmp)