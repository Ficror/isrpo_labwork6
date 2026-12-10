#include <cstdint>
#include <iostream>
#include <vector>
#include "bmp-watermark.h"
#include "bmp/bmp.hpp"

uint8_t BlendColor(uint8_t original, uint8_t mark, double k) {
    return static_cast<uint8_t>(original * (1 - k) + mark * k);
}

int32_t GetRowSize(int32_t width){
    return ((width * 3 + 3) / 4) * 4;
}

bool ApplyWaterMark(bmp::bmp& original, bmp::bmp& mark, bmp::bmp& result, double k) {
    if (k < 0 || k > 1) {
        std::cerr << "coefficient must be between 0 and 1" << "\n";
        return false;
    }
    int32_t original_height = original.GetImageHeight();
    int32_t mark_height = mark.GetImageHeight();
    int32_t original_width = original.GetImageWidth();
    int32_t mark_width = mark.GetImageWidth();

    if (mark_width > original_width || mark_height > original_height){
        std::cerr << "Watermark is larger than original image" << '\n';
        return false;
    }

    //координаты границ для наложения водяного знака снизу справа
    int32_t start_x = original_width - mark_width;
    int32_t start_y = original_height - mark_height;

    //сколько байтов занимает строка изображения
    int32_t original_row_size =  GetRowSize(original_width);
    int32_t mark_row_size =  GetRowSize(mark_width);

    std::vector<uint8_t>& original_pixels = original.GetPixels();
    std::vector<uint8_t>& mark_pixels = mark.GetPixels();
    result = original;
    std::vector<uint8_t> result_pixels = result.GetPixels();

    for(int y = 0; y < mark_height; y++){
        for(int x = 0; x < mark_width; x++){
            //координаты изображений
            int32_t original_y = (original_height - (start_y + y) - 1);
            int32_t original_x = x + start_x;
            int32_t mark_y = mark_height - y - 1;

            int32_t mark_index = mark_row_size * mark_y + x * 3;
            int32_t original_index = original_x * 3 + original_y * original_row_size;
            
            for (int byte_from_pixel = 0; byte_from_pixel < 3; byte_from_pixel++){
                result_pixels[original_index + byte_from_pixel] = BlendColor(
                original_pixels[original_index + byte_from_pixel],
                mark_pixels[mark_index + byte_from_pixel], k);
            }
        }
    }
    
    if (!result.Apply(result_pixels)) {
        return false;
    }
    return true;
}
