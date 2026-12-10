add_library(bmp-watermark bmp-watermark.cpp bmp-watermark.h)
target_include_directories(bmp-watermark PUBLIC ${PROJECT_SOURCE_DIR}/lib)
target_link_libraries(bmp-watermark bmp)