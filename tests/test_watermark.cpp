#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include "bmp/bmp.hpp"
#include "bmp-watermark/bmp-watermark.h"


int RowSize(int width) {
    return ((width * 3 + 3) / 4) * 4;
}

void Write16(std::ofstream& out, uint16_t value) {
    out.put(static_cast<char>(value & 255));
    out.put(static_cast<char>((value >> 8) & 255));
}

void Write32(std::ofstream& out, uint32_t value) {
    for (int i = 0; i < 4; ++i) {
        out.put(static_cast<char>((value >> (8 * i)) & 255));
    }
}

bool WriteTestBmp(const char* filename, int width, int height,
                  uint8_t blue, uint8_t green, uint8_t red) {
    std::ofstream out(filename, std::ios::binary);
    if (!out.is_open() || width <= 0 || height <= 0) {
        return false;
    }

    const int row_size = RowSize(width);
    const uint32_t image_size = row_size * height;

    Write16(out, 0x4D42);
    Write32(out, 54 + image_size);
    Write16(out, 0);
    Write16(out, 0);
    Write32(out, 54);
    Write32(out, 40);
    Write32(out, static_cast<uint32_t>(width));
    Write32(out, static_cast<uint32_t>(height));
    Write16(out, 1);
    Write16(out, 24);
    Write32(out, 0);
    Write32(out, image_size);
    Write32(out, 0);
    Write32(out, 0);
    Write32(out, 0);
    Write32(out, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            out.put(static_cast<char>(blue));
            out.put(static_cast<char>(green));
            out.put(static_cast<char>(red));
        }
        for (int padding = width * 3; padding < row_size; ++padding) {
            out.put(0);
        }
    }
    return out.good();
}

bool LoadBmp(const char* filename, bmp::bmp& image) {
    std::ifstream in(filename, std::ios::binary);
    return image.Load(in);
}

void CheckPixel(const std::vector<uint8_t>& pixels, int width,
                int x, int y, uint8_t blue, uint8_t green, uint8_t red) {
    const int index = (RowSize(width) * y) + x * 3;
    assert(pixels[index] == blue);
    assert(pixels[index + 1] == green);
    assert(pixels[index + 2] == red);
}

void TestWatermark() {
    assert(WriteTestBmp("test_original.bmp", 5, 5, 0, 0, 200));
    assert(WriteTestBmp("test_mark.bmp", 2, 2, 200, 0, 0));

    bmp::bmp original;
    bmp::bmp mark;
    assert(LoadBmp("test_original.bmp", original));
    assert(LoadBmp("test_mark.bmp", mark));

    const std::vector<uint8_t> original_copy = original.GetPixels();
    std::vector<uint8_t> result;

    assert(ApplyWaterMark(original, mark, result, 0.5));
    assert(result.size() == original_copy.size());
    assert(original.GetPixels() == original_copy);

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 5; ++x) {
            if (x >= 3 && y < 2) {
                CheckPixel(result, 5, x, y, 100, 0, 100);
            } else {
                CheckPixel(result, 5, x, y, 0, 0, 200);
            }
        }
    }

    assert(ApplyWaterMark(original, mark, result, 0.0));
    assert(result == original_copy);

    assert(ApplyWaterMark(original, mark, result, 1.0));
    CheckPixel(result, 5, 4, 0, 200, 0, 0);
    CheckPixel(result, 5, 0, 0, 0, 0, 200);

    assert(!ApplyWaterMark(original, mark, result, -0.1));
    assert(!ApplyWaterMark(original, mark, result, 1.1));

    assert(WriteTestBmp("test_big_mark.bmp", 6, 6, 0, 0, 0));
    bmp::bmp big_mark;
    assert(LoadBmp("test_big_mark.bmp", big_mark));
    assert(!ApplyWaterMark(original, big_mark, result, 0.5));
}


int main() {
    TestWatermark();
    std::cout << "All watermark tests passed!\n";
    return 0;
}